// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _TestComponent_h
#define _TestComponent_h

#include <cisstMultiTask/mtsTaskPeriodic.h>

#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnClassServices.h>
#include <cisstCommon/cmnClassRegisterMacros.h>

class TestComponent : public mtsTaskPeriodic {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

private:
    mtsDouble CounterDouble;
    mtsInt CounterInt;
    mtsBool CounterBool;
    mtsFunctionWrite EventWriteInt;
    mtsFunctionVoid EventVoid;

public:
    TestComponent();
    virtual void Run(void) override;
    virtual void Configure(const std::string & file) override;
    void CommandVoid();
    void CommandQualifiedReadDouble(const mtsDouble &, mtsStdString &) const;
    void CommandWriteReturnBool(const mtsBool &, mtsStdString &);
    void CommandSleep(void);
};

CMN_DECLARE_SERVICES_INSTANTIATION(TestComponent);

#endif // _TestComponent_h
