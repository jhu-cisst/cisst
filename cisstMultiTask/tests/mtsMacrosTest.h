// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-06-11
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class mtsMacrosTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsMacrosTest);
    CPPUNIT_TEST(TestMTS_DECLARE_MEMBER_AND_ACCESSORS);
    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}
    
    /*! Test the MTS_DECLARE_MEMBER_AND_ACCESSORS */
    void TestMTS_DECLARE_MEMBER_AND_ACCESSORS(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsMacrosTest);

