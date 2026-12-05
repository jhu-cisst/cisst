// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-11-18
//
// Copyright (c) 2014 Johns Hopkins University

#ifndef _nmrIncludesTest_h
#define _nmrIncludesTest_h

#include <cisstCommon/cmnPortability.h>

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

// this is the test, making sure the header file exists and it can be parsed
#include <cisstNumerical.h>

class nmrIncludesTest: public CppUnit::TestCase
{
    CPPUNIT_TEST_SUITE(nmrIncludesTest);
    {
        CPPUNIT_TEST(TestIncludes);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp()
    {}

    void tearDown()
    {}

    void TestIncludes(void);
};

#endif // _nmrIncludesTest_h
