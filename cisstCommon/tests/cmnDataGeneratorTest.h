// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-11-01
//
// Copyright (c) 2013 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>



class cmnDataGeneratorTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnDataGeneratorTest);
    {
        CPPUNIT_TEST(TestInheritance);
        CPPUNIT_TEST(TestAccessors);
        CPPUNIT_TEST(TestCopy);
        CPPUNIT_TEST(TestBinarySerialization);
        CPPUNIT_TEST(TestTextSerialization);
        CPPUNIT_TEST(TestScalars);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestInheritance(void);
    void TestAccessors(void);
    void TestCopy(void);
    void TestBinarySerialization(void);
    void TestTextSerialization(void);
    void TestScalars(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnDataGeneratorTest);
