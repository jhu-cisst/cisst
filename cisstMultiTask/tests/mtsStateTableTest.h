// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-03-05
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstMultiTask/mtsStateData.h>

#include <string>

class mtsStateTableTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsStateTableTest);
    {
        CPPUNIT_TEST(TestGetStateVectorID);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void);

    void tearDown(void);

    void TestGetStateVectorID(void);
};
