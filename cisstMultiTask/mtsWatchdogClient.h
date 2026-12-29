// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2014
//
// Copyright (c) 2014 Johns Hopkins University

// TODO BB: Do we still use this anywhere?

#ifndef _mtsWatchdogClient_h
#define _mtsWatchdogClient_h

#include <cisstCommon/cmnRegisteredObject.h>
#include <cisstOSAbstraction/osaStopwatch.h>
#include <cisstMultiTask/mtsFunctionRead.h>
#include <cisstMultiTask/mtsFunctionWrite.h>
#include <cisstMultiTask/mtsFunctionVoid.h>

class mtsWatchdogClient: public cmnRegisteredObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION);
protected:
    osaStopwatch<std::chrono::steady_clock> StopWatch;
    double Timeout;
    struct {
        mtsFunctionRead  ReadState;
        mtsFunctionWrite WriteState;
        mtsFunctionVoid  ResetState;
    } Watchdog;

    bool IsOK;
public:
    mtsWatchdogClient():
        Timeout(0),
        IsOK(false)
    {};

    ~mtsWatchdogClient() {};

    void AddToRequiredInterface(mtsInterfaceRequired & reqInt);

    void SetTimeoutPeriod(const double & seconds) {
        Timeout = seconds;
    }

    bool Start(void);

    // true if everything is ok;
    bool CheckAndUpdate(void);
    bool Reset(void);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsWatchdogClient);

#endif // _mtsWatchdogClient_h
