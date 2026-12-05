// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kappor
// Created on: 2005-07-28
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include "nmrPInverseSolverTest.h"

void nmrPInverseSolverTest::TestSolveBookExample(void) {

    /*! data and results for matlab */
    /* Memory allocation */
    nmrPInverseSolver pInverse(Input);
    
    /* Solve */
    pInverse.Solve(Input);
    for (int rr = 0; rr < 15; rr++) {
	    for (int cc = 0; cc < 15; cc++) {
		    CPPUNIT_ASSERT_DOUBLES_EQUAL(pInverse.GetPInverse().at(rr, cc), Output(rr, cc), 1.0e-5);
	    }
    }
}

CPPUNIT_TEST_SUITE_REGISTRATION(nmrPInverseSolverTest);

