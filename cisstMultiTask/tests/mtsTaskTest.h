// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-03-05
//
// Copyright (c) 2009-2023 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <cisstMultiTask/mtsTaskPeriodic.h>

#include <string>


class mtsTaskTestTask : public mtsTaskPeriodic {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, 5);

public:
    mtsTaskTestTask(const std::string & name,
                    double period);
    virtual ~mtsTaskTestTask() {}

    // implementation of four methods that are pure virtual in mtsTask
    void Configure(const std::string &) override {}
    void Startup(void) override {}
    void Run(void) override {}
    void Cleanup(void) override {}
    void TestGetStateVectorID(void);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsTaskTestTask);


class mtsTaskTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsTaskTest);
    {
        CPPUNIT_TEST(TestGetStateVectorID);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {}

    void tearDown(void) {}

    void TestGetStateVectorID(void);
};
