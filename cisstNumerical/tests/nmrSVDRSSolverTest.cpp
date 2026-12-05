// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor
// Created on: 2005-07-28
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include "nmrSVDRSSolverTest.h"


void nmrSVDRSSolverTest::TestSolveBookExample(void) {

    /*! data and results for matlab */
    /* Memory allocation */
    nmrSVDRSSolver SVDRSSolver(InputMatrix, InputMatrixRS);
    
    /* Solve */
    SVDRSSolver.Solve(InputMatrix, InputMatrixRS);
    /* InputMatrix is now replaced by V and InputMatrixRS is replaced by U^t * B */
    vctDynamicMatrix<double> pS(15, 15, VCT_COL_MAJOR);
    pS.SetAll(0.);
    for (int rr = 0; rr < 15; rr++) {
	    double singularValue;
	    if ((singularValue = SVDRSSolver.GetS().at(rr, 0)) != 0) pS(rr, rr) = 1/singularValue;
    }
    for (int rr = 0; rr < 15; rr++) {
	    CPPUNIT_ASSERT_DOUBLES_EQUAL(SVDRSSolver.GetS().at(rr, 0), OutputS(rr, 0), 1.0e-5);
    }
    vctDynamicMatrix<double> X(15, 3, VCT_COL_MAJOR);
    X = InputMatrix * pS * InputMatrixRS;
    for (int rr = 0; rr < 15; rr++) {
	    for (int cc = 0; cc < 3; cc++) {
		    CPPUNIT_ASSERT_DOUBLES_EQUAL(X(rr, cc), OutputX(rr, cc), 1.0e-5);
	    }
    }
}


CPPUNIT_TEST_SUITE_REGISTRATION(nmrSVDRSSolverTest);

