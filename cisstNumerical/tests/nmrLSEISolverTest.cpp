// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-31
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include "nmrLSEISolverTest.h"


void nmrLSEISolverTest::TestSolveBookExample(void) {
    nmrLSEISolver LSEISolver(E, A, G);
    
    /* Solve */
    LSEISolver.Solve(E, f, A, b, G, h);

    CPPUNIT_ASSERT_DOUBLES_EQUAL(RX(0, 0), LSEISolver.GetX()(0, 0), 1.0e-5);
    CPPUNIT_ASSERT_DOUBLES_EQUAL(RX(1, 0), LSEISolver.GetX()(1, 0), 1.0e-5);
    CPPUNIT_ASSERT_DOUBLES_EQUAL(RX(2, 0), LSEISolver.GetX()(2, 0), 1.0e-5);
    CPPUNIT_ASSERT_DOUBLES_EQUAL(RX(3, 0), LSEISolver.GetX()(3, 0), 1.0e-5);
}

CPPUNIT_TEST_SUITE_REGISTRATION(nmrLSEISolverTest);

