// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class vctDataFunctionsTransformationsTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctDataFunctionsTransformationsTest);
    {
        CPPUNIT_TEST(TestFrm3DataCopy);
        CPPUNIT_TEST(TestFrm3BinarySerializationStream);
        CPPUNIT_TEST(TestFrm3Scalar);
        CPPUNIT_TEST(TestFrm4x4DataCopy);
        CPPUNIT_TEST(TestFrm4x4BinarySerializationStream);
        CPPUNIT_TEST(TestFrm4x4Scalar);

    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestFrm3DataCopy(void);
    void TestFrm3BinarySerializationStream(void);
    void TestFrm3Scalar(void);
    void TestFrm4x4DataCopy(void);
    void TestFrm4x4BinarySerializationStream(void);
    void TestFrm4x4Scalar(void);
};
