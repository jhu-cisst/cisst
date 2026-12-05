// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-02-02
//
// Copyright (c) 2012 Johns Hopkins University

#include <cisstCommon/cmnConstants.h>
#include "serverWithDelay.h"

// required to implement the class services, see cisstCommon
CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(serverWithDelay, mtsTaskPeriodic, mtsTaskPeriodicConstructorArg);

serverWithDelay::serverWithDelay(const std::string & componentName, double period):
    mtsComponentAddLatency(componentName, period)
{
    mtsInterfaceRequired * interfaceRequired = this->AddInterfaceRequired("Required");
    mtsInterfaceProvided * interfaceProvided = this->AddInterfaceProvided("Provided");
    this->AddCommandVoidDelayed(interfaceRequired, "Void",
                                interfaceProvided);
    this->AddCommandWriteDelayed<mtsInt>(interfaceRequired, "Write",
                                         interfaceProvided);
    this->AddCommandReadDelayed<mtsInt>(interfaceRequired, "Read",
                                        interfaceProvided);
    this->AddCommandQualifiedReadDelayed<mtsInt, mtsInt>(interfaceRequired, "QualifiedRead",
                                                         interfaceProvided);
    this->AddEventVoidDelayed(interfaceRequired, "EventVoid",
                              interfaceProvided);
    this->AddEventWriteDelayed<mtsInt>(interfaceRequired, "EventWrite",
                                       interfaceProvided);
}
