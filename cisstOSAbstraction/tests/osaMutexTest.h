// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2008-01-30
//
// Copyright (c) 2007-2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class osaMutexTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(osaMutexTest);
    {
        CPPUNIT_TEST(TestMutexLockBlocks);
        CPPUNIT_TEST(TestCriticalSectionLockBlocks);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    /*! Check that locks do block */
    void TestMutexLockBlocks(void);
    void TestCriticalSectionLockBlocks(void);
};
