// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2013-09-23
//
// Copyright (c) 2013 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class mtsSocketProxyTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsSocketProxyTest);

    CPPUNIT_TEST(TestCommandHandle);

    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}
    
    void TestCommandHandle(void);

};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsSocketProxyTest);

