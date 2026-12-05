// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-04-24
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include "cisstCommon/cmnSearchPath.h"

class cmnSearchPathTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnSearchPathTest);
    CPPUNIT_TEST(TestAdd);
    CPPUNIT_TEST(TestFind);
    CPPUNIT_TEST(TestRemove);
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Test the Add method */
    void TestAdd(void);

    /*! Test the Find method */
    void TestFind(void);

    /*! Test the Remove and Has methods */
    void TestRemove(void);

};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnSearchPathTest);

