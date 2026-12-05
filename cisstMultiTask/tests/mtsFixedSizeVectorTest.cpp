// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-02-27
//
// Copyright (c) 2010-2026 Johns Hopkins University

#include "mtsFixedSizeVectorTest.h"
#include <cisstVector/vctRandomFixedSizeVector.h>

template <class _elementType, vct::size_type _size>
void mtsFixedSizeVectorTest::TestConversion(void)
{
    typedef _elementType value_type;
    typedef mtsFixedSizeVector<value_type, _size> VectorType;
    typedef typename VectorType::VectorType InternalVectorType;
    InternalVectorType original;
    vctRandom(original, static_cast<value_type>(0), static_cast<value_type>(10));
    // test copy ctor from internal type
    VectorType copyByConstructor(original);
    CPPUNIT_ASSERT(copyByConstructor.Equal(original));
    // test assign from internal type
    VectorType copyByAssign = original;
    CPPUNIT_ASSERT(copyByConstructor.Equal(original));
    // test assign to internal type
    InternalVectorType copy;
    copy = copyByConstructor;
    CPPUNIT_ASSERT(copy.Equal(copyByConstructor));
}

void mtsFixedSizeVectorTest::TestConversionDouble3(void)
{
    TestConversion<double, 3>();
}

void mtsFixedSizeVectorTest::TestConversionDouble6(void)
{
    TestConversion<double, 6>();
}

void mtsFixedSizeVectorTest::TestConversionInt6(void)
{
    TestConversion<int, 6>();
}

void mtsFixedSizeVectorTest::TestConversionInt3(void)
{
    TestConversion<int, 3>();
}
