// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-02-05
//
// Copyright (c) 2007-2007 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstVector/vctQuaternionBase.h>


class vctQuaternionBaseTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctQuaternionBaseTest);
    CPPUNIT_TEST(TestConstructorsDouble);
    CPPUNIT_TEST(TestConstructorsFloat);
    CPPUNIT_TEST(TestProductDouble);
    CPPUNIT_TEST(TestProductFloat);
    CPPUNIT_TEST(TestConjugateDouble);
    CPPUNIT_TEST(TestConjugateFloat);
    CPPUNIT_TEST(TestNormalizeDouble);
    CPPUNIT_TEST(TestNormalizeFloat);
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Test the constructors. */
    template<class _elementType>
        void TestConstructors(void);
    void TestConstructorsDouble(void);
    void TestConstructorsFloat(void);

    /*! Test the product methods */
    template<class _elementType>
        void TestProduct(void);
    void TestProductDouble(void);
    void TestProductFloat(void);
    
    /*! Test the conjugate methods */
    template<class _elementType>
        void TestConjugate(void);
    void TestConjugateDouble(void);
    void TestConjugateFloat(void);
    
    /*! Test the normalize methods */
    template<class _elementType>
        void TestNormalize(void);
    void TestNormalizeDouble(void);
    void TestNormalizeFloat(void);
};

