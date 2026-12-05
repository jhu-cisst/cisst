// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2008-01-30
//
// Copyright (c) 2007-2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class osaThreadSignalTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(osaThreadSignalTest);
    {
        CPPUNIT_TEST(TestWaitBlocks);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    /*! Check that waits do block */
    void TestWaitBlocks(void);
};
