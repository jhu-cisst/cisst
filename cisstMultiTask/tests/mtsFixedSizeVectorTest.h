// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-02-27
//
// Copyright (c) 2010 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstMultiTask/mtsFixedSizeVectorTypes.h>

class mtsFixedSizeVectorTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsFixedSizeVectorTest);

    CPPUNIT_TEST(TestConversionDouble3);
    CPPUNIT_TEST(TestConversionDouble6);
    CPPUNIT_TEST(TestConversionInt3);
    CPPUNIT_TEST(TestConversionInt6);

    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}

    template <class _elementType, vct::size_type _size>
    void TestConversion(void);
    void TestConversionDouble3(void);
    void TestConversionDouble6(void);
    void TestConversionInt3(void);
    void TestConversionInt6(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsFixedSizeVectorTest);

