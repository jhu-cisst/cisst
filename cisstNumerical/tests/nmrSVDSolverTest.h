// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-07-22
//
// Copyright (c) 2005-2007 Johns Hopkins University

#ifndef _nmrSVDSolverTest_h
#define _nmrSVDSolverTest_h

// The class nmrSVDSolver is obsolete but we still want to test it for a while
#include <cisstCommon/cmnPortability.h>
#ifdef CISST_COMPILER_IS_MSVC
#pragma warning (disable: 4996)
#endif

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstNumerical/nmrSVDSolver.h>

class nmrSVDSolverTest : public CppUnit::TestCase
{
    CPPUNIT_TEST_SUITE(nmrSVDSolverTest);

    CPPUNIT_TEST(TestDynamicColumnMajor);
    CPPUNIT_TEST(TestDynamicRowMajor);

    CPPUNIT_TEST(TestFixedSizeColumnMajor);
    CPPUNIT_TEST(TestFixedSizeRowMajor);

    CPPUNIT_TEST_SUITE_END();

public:

    void setUp()
    {}
    
    void tearDown()
    {}
    
    /*! Templated generic test */
    template <class _matrixType>
    void GenericTest(_matrixType & input);

    /*! Test using column major matrices. */
    void TestDynamicColumnMajor(void);

    /*! Test using column major matrices. */
    void TestDynamicRowMajor(void);

    void TestFixedSizeColumnMajor(void);

    void TestFixedSizeRowMajor(void);
};


#endif // _nmrSVDSolverTest_h

