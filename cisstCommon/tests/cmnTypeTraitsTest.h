// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ofri Sadowsky
// Created on: 2004-04-02
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstCommon/cmnTypeTraits.h>


class cmnTypeTraitsTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnTypeTraitsTest);
    CPPUNIT_TEST(TestFloatingPointsDouble);
    CPPUNIT_TEST(TestFloatingPointsFloat);
    CPPUNIT_TEST(TestNonFloatingPointsInt);
    CPPUNIT_TEST(TestNonFloatingPointsChar);
    CPPUNIT_TEST(TestIsDerivedFrom);
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Tests for floating points */
    template <class _elementType>
        void TestFloatingPoints(void);
    void TestFloatingPointsDouble(void);
    void TestFloatingPointsFloat(void);

    /*! Tests for non floating points */
    template <class _elementType>
        void TestNonFloatingPoints(void);
    void TestNonFloatingPointsInt(void);
    void TestNonFloatingPointsChar(void);

    /*! Test for cmnIsDerivedFrom */
    void TestIsDerivedFrom(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnTypeTraitsTest);

