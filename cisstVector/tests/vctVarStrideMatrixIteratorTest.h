// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky, Anton Deguet
// Created on: 2004-11-18
//
// Copyright (c) 2004-2007 Johns Hopkins University

#ifndef _vctVarStrideMatrixIteratorTest_h
#define _vctVarStrideMatrixIteratorTest_h

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstCommon/cmnRandomSequence.h>
#include <cisstVector/vctDynamicMatrix.h>
#include <cisstVector/vctDynamicMatrixRef.h>

#include "vctGenericIteratorTest.h"

/*! A concrete implementation of the generic iterator tests for the case of
  dynamic vectors and subsequences.  The test use randomly-initialized iterators
  on a fixed-size vector of size 60.
  \sa vctGenericIteratorTest
*/
class vctVarStrideMatrixIteratorTest: public CppUnit::TestCase
{
    CPPUNIT_TEST_SUITE(vctVarStrideMatrixIteratorTest);
    
    CPPUNIT_TEST(TestIncrementDecrementForMatrix);
    CPPUNIT_TEST(TestDecrementIncrementForMatrix);
    CPPUNIT_TEST(TestPreAndPostIncrementAndDecrementForMatrix);
    CPPUNIT_TEST(TestContainerSizeForIncrementMatrix);
    CPPUNIT_TEST(TestContainerSizeForDecrementMatrix);
    CPPUNIT_TEST(TestContainerSizeForReverseIncrementMatrix);
    CPPUNIT_TEST(TestContainerSizeForReverseDecrementMatrix);
    CPPUNIT_TEST(TestAdditionAndSubtractionSymmetryForMatrix);
    CPPUNIT_TEST(TestAdditionAndIncrementEquivalenceForMatrix);
    CPPUNIT_TEST(TestOrderingForMatrix);
    CPPUNIT_TEST(TestIncrementDecrementForSubmatrix1);
    CPPUNIT_TEST(TestDecrementIncrementForSubmatrix1);
    CPPUNIT_TEST(TestPreAndPostIncrementAndDecrementForSubmatrix1);
    CPPUNIT_TEST(TestContainerSizeForIncrementSubmatrix1);
    CPPUNIT_TEST(TestContainerSizeForDecrementSubmatrix1);
    CPPUNIT_TEST(TestContainerSizeForReverseIncrementSubmatrix1);
    CPPUNIT_TEST(TestContainerSizeForReverseDecrementSubmatrix1);
    CPPUNIT_TEST(TestAdditionAndSubtractionSymmetryForSubmatrix1);
    CPPUNIT_TEST(TestAdditionAndIncrementEquivalenceForSubmatrix1);
    CPPUNIT_TEST(TestOrderingForSubmatrix1);

    CPPUNIT_TEST_SUITE_END();

 public:
    enum {ROWS = 6, COLS = 7, ROWS1 = 4, COLS1 = 3};
    
    typedef int MatrixElementType;
    typedef vctDynamicMatrix<MatrixElementType> MatrixType;
    typedef MatrixType::Submatrix::Type Submatrix1Type;
    
    typedef GenericIteratorTest<MatrixType> MatrixIteratorTest;
    typedef GenericIteratorTest<Submatrix1Type> Submatrix1Test;
    
 protected:
    MatrixType MyMatrix;
    cmnRandomSequence & RandomGenerator;
    Submatrix1Type Submatrix1;
    
 public:
    vctVarStrideMatrixIteratorTest():
        MyMatrix(ROWS, COLS),
        RandomGenerator(cmnRandomSequence::GetInstance()),
        Submatrix1(MyMatrix, /* from */ 1, 1, /* size */ ROWS1, COLS1)
    {}
    
    virtual void setUp() {
        unsigned int i;
        for (i = 0; i < MyMatrix.size(); ++i) {
            MyMatrix.at(i) = i;
        }
    }
    
    void TestIncrementDecrementForMatrix(void);
    void TestDecrementIncrementForMatrix(void);
    void TestPreAndPostIncrementAndDecrementForMatrix(void);
    void TestContainerSizeForIncrementMatrix(void);
    void TestContainerSizeForDecrementMatrix(void);
    void TestContainerSizeForReverseIncrementMatrix(void);
    void TestContainerSizeForReverseDecrementMatrix(void);
    void TestAdditionAndSubtractionSymmetryForMatrix(void);
    void TestAdditionAndIncrementEquivalenceForMatrix(void);
    void TestOrderingForMatrix(void);
    
    void TestIncrementDecrementForSubmatrix1(void);
    void TestDecrementIncrementForSubmatrix1(void);
    void TestPreAndPostIncrementAndDecrementForSubmatrix1(void);
    void TestContainerSizeForIncrementSubmatrix1(void);
    void TestContainerSizeForDecrementSubmatrix1(void);
    void TestContainerSizeForReverseIncrementSubmatrix1(void);
    void TestContainerSizeForReverseDecrementSubmatrix1(void);
    void TestAdditionAndSubtractionSymmetryForSubmatrix1(void);
    void TestAdditionAndIncrementEquivalenceForSubmatrix1(void);
    void TestOrderingForSubmatrix1(void);
};


#endif  // _vctVarStrideMatrixIteratorTest_h

