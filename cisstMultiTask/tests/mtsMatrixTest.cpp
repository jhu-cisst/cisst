// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include "mtsMatrixTest.h"
#include <cisstVector/vctRandomDynamicMatrix.h>

template <class _elementType>
void mtsMatrixTest::TestSetSizeFrom(void)
{
    typedef _elementType value_type;
    typedef mtsMatrix<value_type> MatrixType;
    typedef typename MatrixType::nsize_type nsize_type;
    const nsize_type size(10, 12);
    MatrixType original(size);
    vctRandom(original, static_cast<value_type>(0), static_cast<value_type>(10));
    CPPUNIT_ASSERT(original.sizes() == size);
    MatrixType copyByConstructor(original);
    CPPUNIT_ASSERT(copyByConstructor.Equal(original));
    MatrixType copy;
    CPPUNIT_ASSERT(copy.sizes() == nsize_type(0));
    new(&copy) MatrixType(original);
    CPPUNIT_ASSERT(copy.Equal(original));
}

void mtsMatrixTest::TestSetSizeFromDouble(void)
{
    TestSetSizeFrom<double>();
}

void mtsMatrixTest::TestSetSizeFromInt(void)
{
    TestSetSizeFrom<int>();
}



template <class _elementType>
void mtsMatrixTest::TestConversion(void)
{
    typedef _elementType value_type;
    typedef mtsMatrix<value_type> MatrixType;
    typedef typename MatrixType::MatrixType InternalMatrixType;
    typedef typename MatrixType::nsize_type nsize_type;
    const nsize_type size(10, 12);
    InternalMatrixType original(size);
    vctRandom(original, static_cast<value_type>(0), static_cast<value_type>(10));
    CPPUNIT_ASSERT(original.sizes() == size);
    // test copy ctor from internal type
    MatrixType copyByConstructor(original);
    CPPUNIT_ASSERT(copyByConstructor.Equal(original));
    // test assign from internal type
    MatrixType copyByAssign = original;
    CPPUNIT_ASSERT(copyByConstructor.Equal(original));
    // test assign to internal type
    InternalMatrixType copy;
    CPPUNIT_ASSERT(copy.sizes() == nsize_type(0));
    copy = copyByConstructor;
    CPPUNIT_ASSERT(copy.Equal(copyByConstructor));
}

void mtsMatrixTest::TestConversionDouble(void)
{
    TestConversion<double>();
}

void mtsMatrixTest::TestConversionInt(void)
{
    TestConversion<int>();
}
