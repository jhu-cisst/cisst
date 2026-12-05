// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012-2013 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class vctDataFunctionsFixedSizeVectorJSONTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctDataFunctionsFixedSizeVectorJSONTest);
    {
        CPPUNIT_TEST(TestVector);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestVector(void);
};
