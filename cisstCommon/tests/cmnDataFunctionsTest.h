// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-06-27
//
// Copyright (c) 2011-2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>



class cmnDataFunctionsTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnDataFunctionsTest);
    {
        CPPUNIT_TEST(TestCopyNativeTypes);
        CPPUNIT_TEST(TestBinarySerializationStreamNativeTypes);
        CPPUNIT_TEST(TestBinarySerializationCharNativeTypes);
        CPPUNIT_TEST(TestByteSwapMacros);
        CPPUNIT_TEST(TestDescriptions);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    void TestCopyNativeTypes(void);
    void TestBinarySerializationStreamNativeTypes(void);
    void TestBinarySerializationCharNativeTypes(void);
    void TestByteSwapMacros(void);
    void TestDescriptions(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnDataFunctionsTest);
