// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky
// Created on: 2004-01-01
//
// Copyright (c) 2004-2007 Johns Hopkins University

#ifndef _nmrStandardPolynomialTest_h
#define _nmrStandardPolynomialTest_h

#include "nmrDynAllocPolynomialContainerTest.h"

#include <cisstNumerical/nmrStandardPolynomial.h>

class nmrStandardPolynomialTest : public nmrDynAllocPolynomialContainerTest
{
public:

	static const VariableType VariableValueMax;
	static const PowerType DegreeMax;
	static const double Tolerance;

	// Given a polynomial of the variables x_0, x_1, ... x_{n-1},
	// expand the expression (x_0 + ... + x_{n-1})^d =
	//   \sum_{ |k| = d }  \choose{d}{k} x_0^{k_0} ... x_{n-1}^{k_{n-1}}
	//
	// into a polynomial form.
	// Note: The function does not clear the polynomial before inserting the terms.
	static nmrStandardPolynomial & MakeN_Nomial(nmrStandardPolynomial & polynomial, PowerType degree);

	// Generate a random degree N-nomial and initialize it with random variables.
	// Evaluate the polynomial and compare the result with the expected (sum(variables)^d).
	static void TestN_Nomial(nmrStandardPolynomial & polynomial,
        nmrMultiVariablePowerBasis & powerBasis,
        cmnRandomSequence & randomGenerator);
    void TestN_Nomial()
    {
        TestN_Nomial(ConcreteTestTarget, ConcreteTestTargetVariables, RandomGenerator);
    }

    void setUp()
    {
        SetRandomVariables(ConcreteTestTargetVariables, RandomGenerator);
    }

    nmrStandardPolynomialTest()
        : ConcreteTestTargetVariables(DefaultNumVariables, RandomGenerator.ExtractRandomInt(1, DegreeMax + 1) )
        , ConcreteTestTarget(DefaultNumVariables, 0, ConcreteTestTargetVariables.GetMaxDegree() )
    {
        TestTarget = &ConcreteTestTarget;
        DynAllocTestTarget = & ConcreteTestTarget;
        TestTargetVariables = &ConcreteTestTargetVariables;
    }

    CPPUNIT_TEST_SUB_SUITE(nmrStandardPolynomialTest, nmrDynAllocPolynomialContainerTest);
    CPPUNIT_TEST( TestN_Nomial );
    CPPUNIT_TEST_SUITE_END();

protected:
    nmrMultiVariablePowerBasis::StandardPowerBasis ConcreteTestTargetVariables;
    nmrStandardPolynomial ConcreteTestTarget;
};

#endif  // _nmrStandardPolynomialTest_h
