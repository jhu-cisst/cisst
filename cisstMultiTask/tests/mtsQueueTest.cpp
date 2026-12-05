// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include "mtsQueueTest.h"
#include "mtsMacrosTestClasses.h"
#include <cisstVector/vctRandom.h>

void mtsQueueTest::TestQueue_mtsDouble(void)
{
    // test default constructor
    mtsQueueGeneric queue;
    CPPUNIT_ASSERT_EQUAL(queue.GetSize(), static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), static_cast<size_t>(0));
    CPPUNIT_ASSERT(queue.IsEmpty());
    CPPUNIT_ASSERT(queue.IsFull());

    // test resize
    const mtsDouble original = 1.2345;
    const size_t size = 100;
    queue.SetSize(size, original);
    CPPUNIT_ASSERT_EQUAL(queue.GetSize(), size);
    CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), static_cast<size_t>(0));
    CPPUNIT_ASSERT(queue.IsEmpty());
    CPPUNIT_ASSERT(!queue.IsFull());

    mtsDouble element;
    mtsGenericObject * basePointer;
    mtsDouble * retrieved;

    // test with one element, fill the queue at least twice to test circular buffer
    size_t index;
    for (index = 0; index < 3 * queue.GetSize(); index++) {
        element = static_cast<double>(index);
        queue.Put(element);
        CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), static_cast<size_t>(1));
        basePointer = queue.Peek();
        CPPUNIT_ASSERT(basePointer);
        CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), static_cast<size_t>(1));
        retrieved = dynamic_cast<mtsDouble *>(basePointer);
        CPPUNIT_ASSERT(retrieved);
        CPPUNIT_ASSERT_EQUAL(retrieved->Data, static_cast<double>(index));
        basePointer = queue.Get();
        CPPUNIT_ASSERT(basePointer);
        CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), static_cast<size_t>(0));
        retrieved = dynamic_cast<mtsDouble *>(basePointer);
        CPPUNIT_ASSERT(retrieved);
        CPPUNIT_ASSERT_EQUAL(retrieved->Data, static_cast<double>(index));
    }

    CPPUNIT_ASSERT(queue.IsEmpty());
    CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), static_cast<size_t>(0));

    // test filling it up
    for (index = 0; index < queue.GetSize(); index++) {
        element = static_cast<double>(index);
        CPPUNIT_ASSERT(queue.Put(element));
        CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), index + 1);
        CPPUNIT_ASSERT(!queue.IsEmpty());
    }
    CPPUNIT_ASSERT(queue.IsFull());

    // test peek and empty
    for (index = 0; index < queue.GetSize(); index++) {
        // peek only
        basePointer = queue.Peek();
        CPPUNIT_ASSERT(basePointer);
        CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), queue.GetSize() - index);
        retrieved = dynamic_cast<mtsDouble *>(basePointer);
        CPPUNIT_ASSERT(retrieved);
        CPPUNIT_ASSERT_EQUAL(retrieved->Data, static_cast<double>(index));
        // get element
        basePointer = queue.Get();
        CPPUNIT_ASSERT(basePointer);
        CPPUNIT_ASSERT_EQUAL(queue.GetAvailable(), queue.GetSize() - index - 1);
        retrieved = dynamic_cast<mtsDouble *>(basePointer);
        CPPUNIT_ASSERT(retrieved);
        CPPUNIT_ASSERT_EQUAL(retrieved->Data, static_cast<double>(index));
    }
    CPPUNIT_ASSERT(queue.IsEmpty());
}


void mtsQueueTest::TestConstructorDestructorCalls(void)
{
    // reset all counters
    mtsMacrosTestClassB::ResetAllCounters();
    mtsMacrosTestClassBProxy original;
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DefaultConstructorCalls, static_cast<size_t>(1));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::CopyConstructorCalls, static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DestructorCalls, static_cast<size_t>(0));

    // test default constructor
    mtsQueueGeneric * queue = new mtsQueueGeneric;

    // test constructor call when set size
    const size_t size = 100;
    size_t index;
    mtsMacrosTestClassB::ResetAllCounters();
    queue->SetSize(size, original);
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DefaultConstructorCalls, static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::CopyConstructorCalls, size + 1);
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DestructorCalls, static_cast<size_t>(0));

    // test a couple of Put and Get
    mtsMacrosTestClassB::ResetAllCounters();
    for (index = 0; index < size; index++) {
        CPPUNIT_ASSERT(queue->Put(original));
    }
    mtsGenericObject * basePointer;
    for (index = 0; index < size; index++) {
        basePointer = queue->Get();
        CPPUNIT_ASSERT(basePointer);
    }
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DefaultConstructorCalls, static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::CopyConstructorCalls, size);
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DestructorCalls, static_cast<size_t>(100));

    // test resize
    mtsMacrosTestClassB::ResetAllCounters();
    queue->SetSize(size * 2, original);
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DefaultConstructorCalls, static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::CopyConstructorCalls, 2 * size + 1);
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DestructorCalls, size + 1);


    // test final delete
    mtsMacrosTestClassB::ResetAllCounters();
    delete queue;
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DefaultConstructorCalls, static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::CopyConstructorCalls, static_cast<size_t>(0));
    CPPUNIT_ASSERT_EQUAL(mtsMacrosTestClassB::DestructorCalls, 2 * size + 1);
}
