// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kappor
// Created on: 2005-07-28
//
// Copyright (c) 2005-2007 Johns Hopkins University

#ifndef _nmrNonLinSolverTest_h
#define _nmrNonLinSolverTest_h

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstNumerical/nmrLSNonLinSolver.h>
#include <cisstNumerical/nmrLSNonLinJacobianSolver.h>
#include <cisstNumerical/nmrFnSolver.h>
#include <cisstNumerical/nmrFnJacobianSolver.h>

class nmrNonLinSolverTest  : public CppUnit::TestCase
{
    CPPUNIT_TEST_SUITE(nmrNonLinSolverTest);
    CPPUNIT_TEST(TestLSNonLinSolver);
    CPPUNIT_TEST(TestLSNonLinJacobianSolver);
    CPPUNIT_TEST(TestFnSolver);
    CPPUNIT_TEST(TestFnJacobianSolver);
    CPPUNIT_TEST_SUITE_END();
protected:
    vctDynamicVector<double> X;
    vctDynamicVector<double> F;
    vctDynamicVector<double> J;
    vctDynamicVector<double> ResultX;
    vctDynamicVector<double> ResultF;
    nmrCallBackFunctionF<nmrUNIQUE_IDENTIFIER_LINE, nmrNonLinSolverTest> callBack;
    nmrCallBackFunctionJ<nmrUNIQUE_IDENTIFIER_LINE, nmrNonLinSolverTest> callBackJ;


public:

    void setUp() {
	    X.SetSize(2);
	    X[0] = -1.2; X[1]= 1.0;
	    F.SetSize(2);
	    J.SetSize(4); 
	    ResultX.SetSize(2);
	    ResultX.SetAll(1.0);
	    ResultF.SetSize(2);
	    ResultF.SetAll(0.0);
	    callBack.Set(this, &nmrNonLinSolverTest::FunctionF);
	    callBackJ.Set(this, &nmrNonLinSolverTest::FunctionJ);
    }

    void tearDown()
    {}

    int FunctionF(vctDynamicVectorRef<double> &x, vctDynamicVectorRef<double> &fvec, long int &Flag);

    int FunctionJ(vctDynamicVectorRef<double> &x, vctDynamicVectorRef<double> &fjac, long int &Flag);

    void TestLSNonLinSolver(void);
    void TestLSNonLinJacobianSolver(void);
    void TestFnSolver(void);
    void TestFnJacobianSolver(void);
};


#endif // _nmrNonLinSolverTest_h

