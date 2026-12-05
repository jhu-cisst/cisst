// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2018-12-16
//
// Copyright (c) 2018 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>


class cmnLoggerTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnLoggerTest);
    {
        CPPUNIT_TEST(TestLoggerFileName);
    }
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    void TestLoggerFileName(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnLoggerTest);
