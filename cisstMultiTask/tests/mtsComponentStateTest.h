// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung, Anton Deguet
// Created on: 2009-11-17
//
// Copyright (c) 2009-2010 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <cisstMultiTask/mtsConfig.h>

class mtsManagerLocal;

class mtsComponentStateTest: public CppUnit::TestFixture
{
private:

    CPPUNIT_TEST_SUITE(mtsComponentStateTest);
    {
        CPPUNIT_TEST(TestOrder);
        CPPUNIT_TEST(TestTransitions);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    mtsComponentStateTest();

    void setUp(void);
    void tearDown(void);
    
    void TestOrder(void);
    void TestTransitions(void);
};
