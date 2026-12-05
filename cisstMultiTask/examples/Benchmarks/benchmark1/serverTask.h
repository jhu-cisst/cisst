// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-08-10
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _serverTask_h
#define _serverTask_h

#include "configuration.h"
#include <cisstMultiTask/mtsTaskPeriodic.h>
#include <cisstParameterTypes/prmPositionCartesianGet.h>

class serverTask: public mtsTaskPeriodic {
    // used to control the log level, 5 by default
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);
protected:

    // type of object used for benchmarks
    typedef prmPositionCartesianGet value_type;

    void Write(const value_type & data);
    void TriggerEvent(const value_type & data);
    mtsFunctionWrite EventWrite;

    value_type ReadValue;

    // time benchmarking
    const osaTimeServer * TimeServer;
    bool BenchmarkDoneMember;
    unsigned int NumberOfskippedElement;
    unsigned int SamplesCollected;
    vctDynamicVector<double> Samples;

public:
    // provide a name for the task and define the frequency (time
    // interval between calls to the periodic Run).  Also used to
    // populate the interface(s)
    serverTask(const std::string & taskName, double period);
    ~serverTask() {};
    void Configure(const std::string & CMN_UNUSED(filename)) override {};
    void Startup(void) override;    // set some initial values
    void Run(void) override;        // performed periodically
    void Cleanup(void) override {}; // user defined cleanup

    bool BenchmarkDone(void) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION(serverTask);

#endif // _serverTask_h
