// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-11-17
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>



class cmnRequiresDeepCopyTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnRequiresDeepCopyTest);
    CPPUNIT_TEST(TestNativesTypes);
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Test the Add method */
    void TestNativesTypes(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnRequiresDeepCopyTest);

