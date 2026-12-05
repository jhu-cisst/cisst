// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-09-09
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _clientTask_h
#define _clientTask_h

#include <cisstMultiTask/mtsTaskPeriodic.h>

class clientTask: public mtsTaskPeriodic {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

protected:
    mtsFunctionQualifiedRead QualifiedReadFunction;

    const osaTimeServer * TimeServer;
    
    unsigned int NumberOfSamplesSkipped;
	unsigned int NumberOfSamplesCollected;
    bool BenchmarkCompleted;

    vctDynamicVector<double> Results;

public:
    // see sineTask.h documentation
    clientTask(const std::string & taskName, double period);
    ~clientTask() {};
    void Configure(const std::string & CMN_UNUSED(filename) = "") override;
    void Startup(void) override;
    void Run(void) override;
    void Cleanup(void) override {};

    bool IsBenchmarkCompleted(void) const;
    void ShowResults();
};

CMN_DECLARE_SERVICES_INSTANTIATION(clientTask);

#endif // _clientTask_h
