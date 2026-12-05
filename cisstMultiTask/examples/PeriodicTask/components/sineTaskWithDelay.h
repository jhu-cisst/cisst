// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-01-24
//
// Copyright (c) 2012 Johns Hopkins University

#ifndef _sineTaskWithDelay_h
#define _sineTaskWithDelay_h

#include <cisstMultiTask/mtsComponentAddLatency.h>

// check if this module is built as a DLL
#ifdef mtsExPeriodicTaskComponents_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif
#include <cisstCommon/cmnExportMacros.h>

// avoid impact on other modules
#undef CISST_THIS_LIBRARY_AS_DLL

class CISST_EXPORT sineTaskWithDelay: public mtsComponentAddLatency {
    // used to control the log level, "Run Error" by default
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);
    void Init(void);

 public:
    sineTaskWithDelay(const std::string & componentName, double period); 
    sineTaskWithDelay(const mtsTaskPeriodicConstructorArg &arg);
};

CMN_DECLARE_SERVICES_INSTANTIATION(sineTaskWithDelay);

#endif // _sineTaskWithDelay_h
