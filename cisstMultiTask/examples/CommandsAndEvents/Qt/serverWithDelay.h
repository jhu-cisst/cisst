// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-02-02
//
// Copyright (c) 2012 Johns Hopkins University

#ifndef _serverWithDelay_h
#define _serverWithDelay_h

#include <cisstMultiTask/mtsComponentAddLatency.h>

class serverWithDelay: public mtsComponentAddLatency {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);

 public:
    serverWithDelay(const std::string & componentName, double period); 
};

CMN_DECLARE_SERVICES_INSTANTIATION(serverWithDelay);

#endif // _serverWithDelay_h
