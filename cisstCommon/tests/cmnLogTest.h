// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-12-21
//
// Copyright (c) 2026 Johns Hopkins University

#pragma once
#ifndef _cmnLogTest_h
#define _cmnLogTest_h

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class cmnLogTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnLogTest);
    CPPUNIT_TEST(TestDefaultFileName);
    CPPUNIT_TEST(TestStreamCaptureAndLevels);
    CPPUNIT_TEST(TestLogStreambuf);
    CPPUNIT_TEST(TestFormatters);
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) override {}
    void tearDown(void) override {}

    void TestDefaultFileName(void);
    void TestStreamCaptureAndLevels(void);
    void TestLogStreambuf(void);
    void TestFormatters(void);
};

CPPUNIT_TEST_SUITE_REGISTRATION(cmnLogTest);

#endif // _cmnLogTest_h
