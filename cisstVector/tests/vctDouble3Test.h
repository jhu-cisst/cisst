// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2003-09-12
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstVector/vctTypes.h>


class vctDouble3Test : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctDouble3Test);
    CPPUNIT_TEST(TestXYZ);
    CPPUNIT_TEST(TestCrossProduct);
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Test the X(), Y() and Z() methods */
    void TestXYZ(void);

    /*! Test the cross product method */
    void TestCrossProduct(void);
};


