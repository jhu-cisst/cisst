// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009-2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class prmPositionCartesianGetTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(prmPositionCartesianGetTest);
    {
        CPPUNIT_TEST(TestConstructors);
        CPPUNIT_TEST(TestSerialize);
        CPPUNIT_TEST(TestBinarySerializationStream);
        CPPUNIT_TEST(TestTextSerializationStream);
        CPPUNIT_TEST(TestScalars);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {}

    void tearDown(void) {}

    void TestConstructors(void);
    void TestSerialize(void);
    void TestBinarySerializationStream(void);
    void TestTextSerializationStream(void);
    void TestScalars(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(prmPositionCartesianGetTest);

