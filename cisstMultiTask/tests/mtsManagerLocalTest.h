// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung, Anton Deguet
// Created on: 2009-11-17
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <cisstMultiTask/mtsConfig.h>

class mtsManagerLocal;

class mtsManagerLocalTest: public CppUnit::TestFixture
{
private:

    CPPUNIT_TEST_SUITE(mtsManagerLocalTest);
    {
        CPPUNIT_TEST(TestInitialize);
        CPPUNIT_TEST(TestConstructor);

        CPPUNIT_TEST(TestAddComponent);
        CPPUNIT_TEST(TestFindComponent);
        CPPUNIT_TEST(TestRemoveComponent);

        CPPUNIT_TEST(TestGetInstance);
        CPPUNIT_TEST(TestGetComponent);
        CPPUNIT_TEST(TestGetNamesOfComponents);
        CPPUNIT_TEST(TestGetProcessName);

        CPPUNIT_TEST(TestConnectLocally);
        CPPUNIT_TEST(TestConnectDisconnect);

        CPPUNIT_TEST(TestGetIPAddressList);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    mtsManagerLocalTest();

    void setUp(void);
    void tearDown(void);

    void TestInitialize(void);
    void TestConstructor(void);

    void TestAddComponent(void);
    void TestFindComponent(void);
    void TestRemoveComponent(void);

    void TestGetInstance(void);
    void TestGetComponent(void);
    void TestGetNamesOfComponents(void);
    void TestGetNamesOfTasks(void);
    void TestGetNamesOfDevices(void);
    void TestGetProcessName(void);

    void TestConnectLocally(void);
    void TestConnectDisconnect(void);

    void TestGetIPAddressList(void);
};
