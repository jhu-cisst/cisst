// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-08-28
//
// Copyright (c) 2012-2013 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include "cisstCommon/cmnCommandLineOptions.h"

class cmnCommandLineOptionsTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnCommandLineOptionsTest);
    {
        CPPUNIT_TEST(TestNoOption);
        CPPUNIT_TEST(TestNoParameter);
        CPPUNIT_TEST(TestOneRequiredString);
        CPPUNIT_TEST(TestOneRequiredStringFail);
        CPPUNIT_TEST(TestOneRequiredStringIntDouble);
        CPPUNIT_TEST(TestRepeatedOptions);
        CPPUNIT_TEST(TestIsSet);
        CPPUNIT_TEST(TestMultipleValues);
        CPPUNIT_TEST(TestBooleanValues);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestNoOption(void);
    void TestNoParameter(void);
    void TestOneRequiredString(void);
    void TestOneRequiredStringFail(void);
    void TestOneRequiredStringIntDouble(void);
    void TestRepeatedOptions(void);
    void TestIsSet(void);
    void TestMultipleValues(void);
    void TestBooleanValues(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnCommandLineOptionsTest);

