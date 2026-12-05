// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-04-02
//
// Copyright (c) 2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class osaTimeServerTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(osaTimeServerTest);
    {
        CPPUNIT_TEST(TestInternalsSize);
        CPPUNIT_TEST(TestMultipleServersSingleThread);
        CPPUNIT_TEST(TestMultipleServersMultiThreads);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    /*! Test that structure for internal size is large enough */
    void TestInternalsSize(void);

    /*! Check that multiple server on a single thread have more or
      less the same origin */
    void TestMultipleServersSingleThread(void);

    /*! Check that multiple server on multiple threads have more or
      less the same origin */
    void TestMultipleServersMultiThreads(void);
};
