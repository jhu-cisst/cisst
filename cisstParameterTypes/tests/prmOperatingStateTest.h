// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-03-18
//
// Copyright (c) 2019 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class prmOperatingStateTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(prmOperatingStateTest);

    CPPUNIT_TEST(TestConstructors);
    CPPUNIT_TEST(TestSerialize);

    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {}

    void tearDown(void) {}

    void TestConstructors(void);
    void TestSerialize(void);
};

CPPUNIT_TEST_SUITE_REGISTRATION(prmOperatingStateTest);
