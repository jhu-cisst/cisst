// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class prmVelocityCartesianGetTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(prmVelocityCartesianGetTest);

    CPPUNIT_TEST(TestConstructors);
    CPPUNIT_TEST(TestSerialize);

    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}
    
    void TestConstructors(void);
    void TestSerialize(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(prmVelocityCartesianGetTest);

