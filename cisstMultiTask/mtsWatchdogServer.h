// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2014
//
// Copyright (c) 2014 Johns Hopkins University

// TODO BB: Do we still use this anywhere?

#ifndef _mtsWatchdogServer_h
#define _mtsWatchdogServer_h

#include <cisstCommon/cmnGenericObject.h>
#include <cisstOSAbstraction/osaStopwatch.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

/// A tool for observing a connection between two components for a set amount of time.
/// \todo Should be easy to merge server and client into a single object. Could integrate into standard component interfaces.

class mtsWatchdogServer: public cmnGenericObject {
    // used to control the log level, "Run Error" by default
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);
protected:
    osaStopwatch<std::chrono::steady_clock> StopWatch;
    double Timeout;

    mtsFunctionWrite * WatchdogReadBool;
    mtsFunctionWrite * WatchdogWriteBool;

    bool IsOK;

    //if false then it was remotely updated
    //set to true locally as an acknowledgment
    bool WatchdogState;

public:
    mtsWatchdogServer(void):
        Timeout(0),
        IsOK(false),
        WatchdogState(true)
    {};
  
    ~mtsWatchdogServer(){};

    void AddToProvidedInterface(mtsInterfaceProvided & provInt, mtsStateTable & stateTable);

    void SetTimeoutPeriod(const double & seconds) {
        Timeout = seconds;
    }

    void Start(void);

    //true if everything is ok;
    bool CheckAndUpdate(void);
    void Reset(void);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsWatchdogServer);

#endif // _mtsWatchdogServer_h
