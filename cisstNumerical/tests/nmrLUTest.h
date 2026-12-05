// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2006-01-10
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _nmrLUTest_h
#define _nmrLUTest_h

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstNumerical/nmrLU.h>

class nmrLUTest : public CppUnit::TestCase
{
    CPPUNIT_TEST_SUITE(nmrLUTest);

    CPPUNIT_TEST(TestDynamicDataColumnMajor);
    CPPUNIT_TEST(TestDynamicUserOutputColumnMajor);

    CPPUNIT_TEST(TestFixedSizeDataColumnMajorMLeqN);
    CPPUNIT_TEST(TestFixedSizeDataColumnMajorMGeqN);

    CPPUNIT_TEST(TestFixedSizeUserOutputColumnMajorMLeqN);
    CPPUNIT_TEST(TestFixedSizeUserOutputColumnMajorMGeqN);

    CPPUNIT_TEST_SUITE_END();

public:

    void setUp()
    {}
    
    void tearDown()
    {}

    template <class _pivotIndicesOwner>
    void GenericTestDynamic(const vctDynamicMatrix<double> & input,
                            const vctDynamicMatrix<double> & output,
                            const vctDynamicConstVectorBase<_pivotIndicesOwner, CISSTNETLIB_INTEGER> & pivotIndices) {
        vctDynamicMatrix<double> P, L, U;
        P.SetSize(nmrLUDynamicData::MatrixPSize(input));
        L.SetSize(nmrLUDynamicData::MatrixLSize(input));
        U.SetSize(nmrLUDynamicData::MatrixUSize(input));
        nmrLUDynamicData::UpdateMatrixP(output, pivotIndices, P);
        nmrLUDynamicData::UpdateMatrixLU(output, L, U);
        
        double error = (input - (P * L * U)).LinfNorm();
        CPPUNIT_ASSERT(error < cmnTypeTraits<double>::Tolerance());
    }

    /*! Generic test for fixed size matrices. */
    template <vct::size_type _rows, vct::size_type _cols, vct::size_type _minmn> 
    void GenericTestFixedSize(const vctFixedSizeMatrix<double, _rows, _cols, VCT_COL_MAJOR> & input,
                              const vctFixedSizeMatrix<double, _rows, _cols, VCT_COL_MAJOR> & output,
                              const vctFixedSizeVector<CISSTNETLIB_INTEGER, _minmn> & pivotIndices);


    /*! Test using column major dynamic matrices. */
    void TestDynamicDataColumnMajor(void);
    void TestDynamicUserOutputColumnMajor(void);

    /*! Test using column major fixed size matrices. */
    void TestFixedSizeDataColumnMajorMLeqN(void);
    void TestFixedSizeDataColumnMajorMGeqN(void);

    /*! Test using column major fixed size matrices. */
    void TestFixedSizeUserOutputColumnMajorMLeqN(void);
    void TestFixedSizeUserOutputColumnMajorMGeqN(void);
};


#endif // _nmrLUTest_h

