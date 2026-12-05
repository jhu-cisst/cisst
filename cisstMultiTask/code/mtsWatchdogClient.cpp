// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2014
//
// Copyright (c) 2014 Johns Hopkins University

#include <cisstMultiTask/mtsWatchdogClient.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>

// required to implement the class services, see cisstCommon
CMN_IMPLEMENT_SERVICES(mtsWatchdogClient);


void mtsWatchdogClient::AddToRequiredInterface(mtsInterfaceRequired &reqInt) {

    // Required interface to match the watchdog on the remote server
    reqInt.AddFunction("GetWatchdogState"   , Watchdog.ReadState);
    reqInt.AddFunction("SetWatchdogState"   , Watchdog.WriteState);
    reqInt.AddFunction("WatchdogReset"      , Watchdog.ResetState);

}

bool mtsWatchdogClient::CheckAndUpdate(void) {

    if (!IsOK)
        return false;
    mtsExecutionResult executionResult;
    bool updatedBool = false;

    //check if variable on the other end is updated to true;
    executionResult = Watchdog.ReadState(updatedBool);
    if (!executionResult.IsOK()) {
        CMN_LOG_CLASS_RUN_ERROR << "Watchdog read var failed \""
                                << executionResult << "\"" << std::endl;
        IsOK = false;
        return false;
    }

    //if it is OK reset watchdogtimer and reset the remote variable to false. return true
    if (updatedBool) {
        if (!Reset())
            return false;
        else
            return true;
    }
    //else check if time has exceeded timeout, if not return true, else return false;
    else if (StopWatch.GetElapsedTime() > Timeout) {
            IsOK = false;
            return false;
    }
    else
        return true;
}

bool mtsWatchdogClient::Reset(void) {
    StopWatch.Reset();
    StopWatch.Start();

    mtsExecutionResult executionResult = Watchdog.WriteState(false);
    if (!executionResult.IsOK()) {
        CMN_LOG_CLASS_RUN_ERROR << "Watchdog write var failed \""
                                << executionResult << "\"" << std::endl;
        IsOK = false;
        return false;
    }

    IsOK = true;
    return true;
}

bool mtsWatchdogClient::Start(void) {
    Reset();
    mtsExecutionResult executionResult = Watchdog.ResetState();
    if (!executionResult.IsOK()) {
        CMN_LOG_CLASS_RUN_ERROR << "Watchdog reset var failed \""
                                << executionResult << "\"" << std::endl;
        IsOK = false;
        return false;
    }
    return true;
}
