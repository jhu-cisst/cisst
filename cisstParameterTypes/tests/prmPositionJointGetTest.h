// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009-2014 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class prmPositionJointGetTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(prmPositionJointGetTest);
    {
        CPPUNIT_TEST(TestConstructors);
        CPPUNIT_TEST(TestSerialize);
        CPPUNIT_TEST(TestTimestamps);
    }
    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}

    void TestConstructors(void);
    void TestSerialize(void);
    void TestTimestamps(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(prmPositionJointGetTest);

