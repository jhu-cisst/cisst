// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-12-02
//
// Copyright (c) 2019-2020 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstVector/vctTransformationTypes.h>

class vctEulerRotationTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(vctEulerRotationTest);
    CPPUNIT_TEST(TestOrderZYX);
    CPPUNIT_TEST(TestOrderZXZ);
    CPPUNIT_TEST(TestOrderYZX);
    CPPUNIT_TEST(TestSingularitiesZXZ);
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void) {
    }

    void tearDown(void) {
    }

    /*! Test that rotation matrix created matches Rz * Ry * Rx */
    void TestOrderZYX(void);

    /*! Test that rotation matrix created matches Rz * Rx * Rz */
    void TestOrderZXZ(void);

    /*! Test that rotation matrix created matches Ry * Rz * Rx */
    void TestOrderYZX(void);

    /*! Test singularities */
    void TestSingularitiesZXZ(void);
};
