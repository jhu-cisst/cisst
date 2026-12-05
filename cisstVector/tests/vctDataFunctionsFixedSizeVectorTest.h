// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class vctDataFunctionsFixedSizeVectorTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctDataFunctionsFixedSizeVectorTest);
    {
        CPPUNIT_TEST(TestDataCopy);
        CPPUNIT_TEST(TestBinarySerializationStream);
        CPPUNIT_TEST(TestTextSerializationStream);
        CPPUNIT_TEST(TestScalar);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestDataCopy(void);
    void TestBinarySerializationStream(void);
    void TestTextSerializationStream(void);
    void TestScalar(void);
};
