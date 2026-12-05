// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstMultiTask/mtsVector.h>

class mtsVectorTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsVectorTest);

    CPPUNIT_TEST(TestSetSizeFromDouble);
    CPPUNIT_TEST(TestSetSizeFromInt);

    CPPUNIT_TEST(TestConversionDouble);
    CPPUNIT_TEST(TestConversionInt);

    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}
    
    /*! Test the SetSizeFrom method */
    template <class _elementType> void TestSetSizeFrom(void);
    void TestSetSizeFromDouble(void);
    void TestSetSizeFromInt(void);

    /*! Test conversion methods (ctor, =, down cast, ...) */
    template <class _elementType> void TestConversion(void);
    void TestConversionDouble(void);
    void TestConversionInt(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsVectorTest);

