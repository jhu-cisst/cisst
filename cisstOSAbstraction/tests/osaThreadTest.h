// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-10-24
//
// Copyright (c) 2007-2007 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstOSAbstraction/osaThread.h>


class osaThreadTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(osaThreadTest);
    CPPUNIT_TEST(TestThreadInternalsSize);
    CPPUNIT_TEST(TestThreadIdInternalsSize);
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Test that structure for internal size is large enough */
    void TestThreadInternalsSize(void);
    void TestThreadIdInternalsSize(void);

};


