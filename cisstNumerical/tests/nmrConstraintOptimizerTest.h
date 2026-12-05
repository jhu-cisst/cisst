// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Paul Wilkening
// Created on: 2014
//
// Copyright (c) 2014 Johns Hopkins University

#ifndef _nmrConstraintOptimizerTest_h
#define _nmrConstraintOptimizerTest_h

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <cisstNumerical/nmrConstraintOptimizer.h>

class nmrConstraintOptimizerTest: public CppUnit::TestCase
{
 public:

    CPPUNIT_TEST_SUITE(nmrConstraintOptimizerTest);
    {
        CPPUNIT_TEST(TestConstructor);
        CPPUNIT_TEST(TestAllocate);
        CPPUNIT_TEST(TestSetRefs);
        CPPUNIT_TEST(TestSolve);
    }
    CPPUNIT_TEST_SUITE_END();

 public:

    void setUp()
    {}

    void tearDown()
    {}

    /*! Test constructor. */
    void TestConstructor(void);

    /*! Test allocate commands */
    void TestAllocate(void);

    /*! Test SetRefs command */
    void TestSetRefs(void);

    /*! Test Solve */
    void TestSolve(void);
};

CPPUNIT_TEST_SUITE_REGISTRATION(nmrConstraintOptimizerTest);

#endif // _nmrConstraintOptimizerTest_h
