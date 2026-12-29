// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2020-06-25
//
// Copyright (c) 2020 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class mtsTypesTestServer;
class mtsTypesTestClient;

class mtsTypesTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsTypesTest);
	{
        CPPUNIT_TEST(TestSetup);
        CPPUNIT_TEST(TestSerialization);
        CPPUNIT_TEST(TestRegisteredFactory);
        CPPUNIT_TEST(TestReconstruction);
        CPPUNIT_TEST(TestSerializationBoundaries);
        CPPUNIT_TEST(TestComponentConstruction);
        CPPUNIT_TEST(TestInt);
        CPPUNIT_TEST(TestDouble);
        CPPUNIT_TEST(TestBool);
		CPPUNIT_TEST(TestStdString);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void);
    void tearDown(void);

    void TestSetup(void);
    void TestSerialization(void);
    void TestRegisteredFactory(void);
    void TestReconstruction(void);
    void TestSerializationBoundaries(void);
    void TestComponentConstruction(void);
    void TestInt(void);
    void TestDouble(void);
    void TestBool(void);
	void TestStdString(void);

protected:
    mtsTypesTestServer * mServer;
    mtsTypesTestClient * mClient;
};
