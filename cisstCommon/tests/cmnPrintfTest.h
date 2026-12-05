// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2018-04-13
//
// Copyright (c) 2018 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class cmnPrintfTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnPrintfTest);
    {
        CPPUNIT_TEST(TestSimpleFormat);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestSimpleFormat(void);
};

CPPUNIT_TEST_SUITE_REGISTRATION(cmnPrintfTest);
