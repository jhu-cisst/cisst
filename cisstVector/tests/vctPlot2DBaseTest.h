// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Joshua Chuang
// Created on: 2011-06-01
//
// Copyright (c) 2011-2014 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstVector/vctPlot2DBase.h>

class vctPlot2DBaseTestClass: public vctPlot2DBase
{
    void RenderInitialize(void) {};
    void RenderResize(double CMN_UNUSED(width), double CMN_UNUSED(height)) {};
    void Render(void) {};
};


class vctPlot2DBaseTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctPlot2DBaseTest);
    {
        CPPUNIT_TEST(TestBufferManipulating);
        CPPUNIT_TEST(TestRangeComputation);
        CPPUNIT_TEST(TestAddScaleSignalLine);
    }
    CPPUNIT_TEST_SUITE_END();

public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    /*! Test the Prepend, Append, SetPoint methods. */
    void TestBufferManipulating(void);

    /*! Test range computation, min, max, ... */
    void TestRangeComputation(void);

    /*! Test API to add and remove scales, signals and lines. */
    void TestAddScaleSignalLine(void);
};
