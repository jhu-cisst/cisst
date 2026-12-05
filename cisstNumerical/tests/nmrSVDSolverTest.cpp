// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-07-22
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include "nmrSVDSolverTest.h"

#include <cisstVector/vctRandomFixedSizeMatrix.h>
#include <cisstVector/vctRandomDynamicMatrix.h>
#include <cisstNumerical/nmrIsOrthonormal.h>


template <class _matrixType>
void nmrSVDSolverTest::GenericTest(_matrixType & input) {
    typedef typename _matrixType::value_type value_type;
    
    /* Keep a copy of original since SVD modifies input */
    vctDynamicMatrix<value_type> inputCopy(input.rows(), input.cols(), input.IsRowMajor());
    inputCopy.Assign(input);
    
    /* Memory allocation */
    nmrSVDSolver SVDSolver(input);

    /* Solve */
    SVDSolver.Solve(input);

    /* Create a diagonal matrix from the singular values */
    vctDynamicMatrix<value_type> matrixS(input.rows(), input.cols(), input.IsRowMajor());
    matrixS.SetAll(0.0);
    matrixS.Diagonal().Assign(SVDSolver.GetS().Column(0));

    /* Recompose */
    vctDynamicMatrix<value_type> product(input.rows(), input.cols(), input.IsRowMajor());
    product = SVDSolver.GetU() * (matrixS * SVDSolver.GetVt());

    /* Compare initial with result */
    value_type error = (inputCopy - product).LinfNorm();
    CPPUNIT_ASSERT(error < cmnTypeTraits<value_type>::Tolerance());

    /* Make sure that both U and V are orthonormal */
    CPPUNIT_ASSERT(nmrIsOrthonormal(SVDSolver.GetU()));
    CPPUNIT_ASSERT(nmrIsOrthonormal(SVDSolver.GetVt()));
}


void nmrSVDSolverTest::TestDynamicColumnMajor(void) {
    int rows, cols;
    cmnRandomSequence & randomSequence = cmnRandomSequence::GetInstance();
    randomSequence.ExtractRandomValue(10, 20, rows);
    randomSequence.ExtractRandomValue(10, 20, cols);
    vctDynamicMatrix<double> input(rows, cols , VCT_COL_MAJOR);
    vctRandom(input, 0.0, 10.0);
    nmrSVDSolverTest::GenericTest(input);
}




void nmrSVDSolverTest::TestDynamicRowMajor(void) {
    int rows, cols;
    cmnRandomSequence & randomSequence = cmnRandomSequence::GetInstance();
    randomSequence.ExtractRandomValue(10, 20, rows);
    randomSequence.ExtractRandomValue(10, 20, cols);
    vctDynamicMatrix<double> input(rows, cols , VCT_ROW_MAJOR);
    vctRandom(input, 0.0, 10.0);
    nmrSVDSolverTest::GenericTest(input);
}




void nmrSVDSolverTest::TestFixedSizeColumnMajor(void) {
    vctFixedSizeMatrix<double, 5, 7, VCT_COL_MAJOR> input;
    vctRandom(input, 0.0, 10.0);
    nmrSVDSolverTest::GenericTest(input);
}


void nmrSVDSolverTest::TestFixedSizeRowMajor(void) {
    vctFixedSizeMatrix<double, 4, 6, VCT_ROW_MAJOR> input;
    vctRandom(input, 0.0, 10.0);
    nmrSVDSolverTest::GenericTest(input);
}




CPPUNIT_TEST_SUITE_REGISTRATION(nmrSVDSolverTest);

