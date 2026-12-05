// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky
// Created on: 2004-10-21
//
// Copyright (c) 2004-2007 Johns Hopkins University

#ifndef _nmrDynAllocPolynomialContainerTest_h
#define _nmrDynAllocPolynomialContainerTest_h

#include "nmrPolynomialBaseTest.h"
#include <cisstNumerical/nmrDynAllocPolynomialContainer.h>

class nmrDynAllocPolynomialContainerTest : public nmrPolynomialBaseTest
{
public:
    typedef nmrPolynomialBaseTest BaseType;

	// Remove one random term from a polynomial. This is one of the terms in the container,
	// and so the function is declared for a nmrDynAllocPolynomialContainer rather than
	// to the abstract nmrPolynomialBase.
	static nmrDynAllocPolynomialContainer & RemoveRandomTerm
		(nmrDynAllocPolynomialContainer & polynomial, cmnRandomSequence & randomGenerator);


	static nmrDynAllocPolynomialContainer & SetRandomCoefficients
		(nmrDynAllocPolynomialContainer & polynomial, cmnRandomSequence & randomGenerator);

	// Test all criteria of emptiness of a polynomial:
	// IsEmpty()
	// GetNumberOfTerms() == 0
	// FirstTermIterator() == EndTermIterator()
	//
	// The given polynomial must be empty for the test to have a chance of success.
	static void TestEmptiness(const nmrDynAllocPolynomialContainer & polynomial);


	// Insert some random terms into the polynomial, then remove all the terms in a random
	// order.  Verify that the polynomial is empty.
	static void TestInsertRemove(nmrDynAllocPolynomialContainer & polynomial,
        cmnRandomSequence & randomGenerator);
    void TestInsertRemove()
    {
        TestInsertRemove(*DynAllocTestTarget, RandomGenerator);
    }

	// Fill all possible terms into the polynomial, then Clear() the polynomial.
	// Verify that the polynomial is empty.  Note that Clear() is not necessarily identical
	// to removing all the terms one by one, and needs to be tested separately (following
	// bug discovery).
	static void TestFillClear(nmrDynAllocPolynomialContainer & polynomial);
    void TestFillClearContainer()
    {
        nmrDynAllocPolynomialContainerTest::TestFillClear(*DynAllocTestTarget);
    }

	// Fill the polynomial with some random terms, and test the different iterator
	// functions.
	static void TestIterator(nmrDynAllocPolynomialContainer & polynomial, cmnRandomSequence & randomGenerator);
    void TestIterator()
    {
        TestIterator(*DynAllocTestTarget, RandomGenerator);
    }

    CPPUNIT_TEST_SUB_SUITE( nmrDynAllocPolynomialContainerTest, nmrPolynomialBaseTest );
    CPPUNIT_TEST( TestInsertRemove );
    CPPUNIT_TEST( TestFillClearContainer );
    CPPUNIT_TEST( TestIterator );
    CPPUNIT_TEST_SUITE_END();

protected:
    nmrDynAllocPolynomialContainer * DynAllocTestTarget;
};


#endif

