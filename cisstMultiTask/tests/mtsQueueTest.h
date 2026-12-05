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

    CPPUNIT_TEST(TestReservationCommit);
    CPPUNIT_TEST(TestReservationRollback);
    CPPUNIT_TEST(TestMailboxNotifiesAfterCommit);
    CPPUNIT_TEST(TestTypedQueue);
    CPPUNIT_TEST(TestTypedBoolQueue);
    CPPUNIT_TEST(TestTypedBoundariesAndResize);
    CPPUNIT_TEST(TestTypedProxyReference);
    CPPUNIT_TEST(TestGenericBoundariesAndRejection);
    CPPUNIT_TEST(TestZeroCapacityAndDefaultConstruction);
    CPPUNIT_TEST(TestPeekedElementHeldUntilPop);
    CPPUNIT_TEST(TestTypedExceptionSafety);
    CPPUNIT_TEST(TestGenericExceptionSafety);
    CPPUNIT_TEST(TestAgainstReferenceModel);
    CPPUNIT_TEST(TestAgainstReferenceModel);
    CPPUNIT_TEST(TestAgainstReferenceModel);
    CPPUNIT_TEST(TestAgainstReferenceModel);

    CPPUNIT_TEST(TestTypedLifetimes);
    CPPUNIT_TEST(TestGenericDefaultConstruction);
    CPPUNIT_TEST(TestTypedConcurrentUsage);
    CPPUNIT_TEST(TestGenericConcurrentUsage);

    CPPUNIT_TEST(TestQueue_mtsDouble);
    CPPUNIT_TEST(TestConstructorDestructorCalls);

    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {}

    void tearDown(void) {}

    void TestReservationCommit(void);
    void TestReservationRollback(void);
    void TestMailboxNotifiesAfterCommit(void);
    void TestTypedQueue(void);
    void TestTypedBoolQueue(void);
    void TestTypedBoundariesAndResize(void);
    void TestTypedProxyReference(void);
    void TestGenericBoundariesAndRejection(void);
    void TestZeroCapacityAndDefaultConstruction(void);
    void TestPeekedElementHeldUntilPop(void);
    void TestTypedExceptionSafety(void);
    void TestGenericExceptionSafety(void);
    void TestAgainstReferenceModel(void);

    void TestTypedLifetimes(void);
    void TestGenericDefaultConstruction(void);
    void TestTypedConcurrentUsage(void);
    void TestGenericConcurrentUsage(void);

    /*! Using a proxy class */
    void TestQueue_mtsDouble(void);

    /*! Tests calls to constructors and detructors */
    void TestConstructorDestructorCalls(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsQueueTest);

