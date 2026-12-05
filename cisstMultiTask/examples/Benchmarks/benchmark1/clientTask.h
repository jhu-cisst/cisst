// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-08-10
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _clientTask_h
#define _clientTask_h

#include "configuration.h"
#include <cisstMultiTask/mtsTaskPeriodic.h>
#include <cisstParameterTypes/prmPositionCartesianGet.h>

class clientTask: public mtsTaskPeriodic {
    // set log level to 5
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

protected:
    
    // type of object used for benchmarks
    typedef prmPositionCartesianGet value_type;
    
    mtsFunctionWrite WriteServer;
    mtsFunctionRead ReadServer;

    mtsFunctionWrite TriggerEvent;
    void EventWriteHandler(const value_type & value);

    // time benchmarking
    const osaTimeServer * TimeServer;
    bool BenchmarkDoneMember;
    unsigned int NumberOfskippedElement;
    unsigned int SamplesCollected;
    vctDynamicVector<double> Samples;

public:
    // see sineTask.h documentation
    clientTask(const std::string & taskName, double period);
    ~clientTask() {};
    void Configure(const std::string & CMN_UNUSED(filename) = "") override;
    void Startup(void) override;
    void Run(void) override;
    void Cleanup(void) override {};

    bool BenchmarkDone(void) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION(clientTask);

#endif // _clientTask_h
