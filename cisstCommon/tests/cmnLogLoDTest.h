// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-11-09
//
// Copyright (c) 2010 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>



class cmnLogLoDTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnLogLoDTest);
    {
        CPPUNIT_TEST(TestLogLevelToIndex);
        CPPUNIT_TEST(TestIndexToLogLevel);
        CPPUNIT_TEST(TestMasks);
        CPPUNIT_TEST(TestIfElse);
    }
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    void TestLogLevelToIndex(void);
    void TestIndexToLogLevel(void);
    void TestMasks(void);
    void TestIfElse(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnLogLoDTest);

