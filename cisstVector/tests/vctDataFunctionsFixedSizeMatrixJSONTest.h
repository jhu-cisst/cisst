// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-06-16
//
// Copyright (c) 2014 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class vctDataFunctionsFixedSizeMatrixJSONTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctDataFunctionsFixedSizeMatrixJSONTest);
    {
        CPPUNIT_TEST(TestMatrix);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestMatrix(void);
};
