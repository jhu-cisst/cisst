// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-09-09
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _serverTask_h
#define _serverTask_h

#include <cisstMultiTask/mtsTaskPeriodic.h>

class serverTask: public mtsTaskPeriodic {

    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

protected:
    void QualifiedRead(const mtsDouble & tic, mtsDouble & toc) const;

public:
    serverTask(const std::string & taskName, double period);
    ~serverTask() {};
    
    void Configure(const std::string & CMN_UNUSED(filename)) override {};
    void Startup(void) override;
    void Run(void) override;
    void Cleanup(void) override {};

    bool IsBenchmarkCompleted(void) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION(serverTask);

#endif // _serverTask_h
