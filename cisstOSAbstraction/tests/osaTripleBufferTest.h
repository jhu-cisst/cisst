// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Martin Kelly, Anton Deguet
// Created on: 2011-03-15
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _osaTripleBufferTest_h
#define _osaTripleBufferTest_h

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class osaTripleBufferTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(osaTripleBufferTest);
    {
        CPPUNIT_TEST(TestLogic);
        CPPUNIT_TEST(TestMultiThreading);
	}
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void);

    /*! Test logic */
    void TestLogic(void);

    /*! Test multi threading */
    void TestMultiThreading(void);
};

#endif // _osaTripleBufferTest_h
