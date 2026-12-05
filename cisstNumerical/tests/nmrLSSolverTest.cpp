// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor
// Created on: 2005-07-28
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include "nmrLSSolverTest.h"


void nmrLSSolverTest::TestSolveBookExample(void) {

    /*! data and results for matlab */
    /* Memory allocation */
    nmrLSSolver LSSolver(InputMatrix, InputMatrixRS);
    
    /* Solve */
    LSSolver.Solve(InputMatrix, InputMatrixRS);
    /* InputMatrix is now replaced by QR factorization and InputMatrixRS is replaced by X */
    for (int rr = 0; rr < 15; rr++) {
	    for (int cc = 0; cc < 3; cc++) {
		    CPPUNIT_ASSERT_DOUBLES_EQUAL(InputMatrixRS(rr, cc), OutputX(rr, cc), 1.0e-5);
	    }
    }
}


CPPUNIT_TEST_SUITE_REGISTRATION(nmrLSSolverTest);

