// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2012-05-26
//
// Copyright (c) 2012 Johns Hopkins University

#ifndef _TestComponent_h
#define _TestComponent_h

#include <cisstMultiTask/mtsTaskPeriodic.h>

#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnClassServices.h>
#include <cisstCommon/cmnClassRegisterMacros.h>

class TestComponent : public mtsTaskPeriodic {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

private:
    mtsDouble Counter;
    mtsDouble ValueSine;
    mtsDouble ValueAbsSine;

 public:
    TestComponent();
    virtual void Run(void) override;
    virtual void Configure(const std::string & file) override;
};

CMN_DECLARE_SERVICES_INSTANTIATION(TestComponent);

#endif // _TestComponent_h
