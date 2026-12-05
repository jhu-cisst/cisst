// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-06-27
//
// Copyright (c) 2011-2013 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>


class cmnDataFunctionsVectorTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnDataFunctionsVectorTest);
    {
        CPPUNIT_TEST(TestCopy);
        CPPUNIT_TEST(TestBinarySerializationStream);
        CPPUNIT_TEST(TestTextSerializationStream);
        CPPUNIT_TEST(TestScalars);
        CPPUNIT_TEST(TestStandardContainers);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestCopy(void);
    void TestTextSerializationStream(void);
    void TestBinarySerializationStream(void);
    void TestScalars(void);
    void TestStandardContainers(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnDataFunctionsVectorTest);
