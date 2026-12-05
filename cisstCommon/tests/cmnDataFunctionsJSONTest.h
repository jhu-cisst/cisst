// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-06-27
//
// Copyright (c) 2011-2013 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>



class cmnDataFunctionsJSONTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnDataFunctionsJSONTest);
    {
        CPPUNIT_TEST(TestNativeTypes);
        CPPUNIT_TEST(TestStdVector);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestNativeTypes(void);
    void TestStdVector(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnDataFunctionsJSONTest);
