// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstMultiTask/mtsQueue.h>
#include <cisstMultiTask/mtsGenericObjectProxy.h>


class mtsQueueTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsQueueTest);

    CPPUNIT_TEST(TestQueue_mtsDouble);
    CPPUNIT_TEST(TestConstructorDestructorCalls);

    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}
    
    /*! Using a proxy class */
    void TestQueue_mtsDouble(void);

    /*! Tests calls to constructors and detructors */
    void TestConstructorDestructorCalls(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsQueueTest);

