// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-08-18
//
// Copyright (c) 2014 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class vctDataFunctionsTransformationsJSONTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctDataFunctionsTransformationsJSONTest);
    {
        CPPUNIT_TEST(TestFrm3);
        CPPUNIT_TEST(TestFrm4x4);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestFrm3(void);
    void TestFrm4x4(void);
};
