// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ali Uneri
// Created on: 2010-01-30
//
// Copyright (c) 2007-2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>


class osaSocketTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(osaSocketTest);
    CPPUNIT_TEST(TestUDP);
    CPPUNIT_TEST(TestTCP);
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {}
    void tearDown(void) {}

    /*! Test UDP connection */
    void TestUDP(void);

    /*! Test TCP connection */
    void TestTCP(void);
};
