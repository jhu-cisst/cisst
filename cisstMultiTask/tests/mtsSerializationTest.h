// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstMultiTask/mtsVector.h>
#include <cisstMultiTask/mtsMatrix.h>
#include <cisstMultiTask/mtsFixedSizeVectorTypes.h>
#include <cisstMultiTask/mtsTransformationTypes.h>

class mtsSerializationTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(mtsSerializationTest);

    CPPUNIT_TEST(TestSerializeRawDoubleQuat);
    CPPUNIT_TEST(TestSerializeRawDoubleQuatRot3);
    CPPUNIT_TEST(TestSerializeRawDoubleAxAnRot3);
    CPPUNIT_TEST(TestSerializeRawDoubleRodRot3);
    CPPUNIT_TEST(TestSerializeRawDoubleMatRot3);
    CPPUNIT_TEST(TestSerializeRawDoubleQuatFrm3);
    CPPUNIT_TEST(TestSerializeRawDoubleMatFrm3);

    CPPUNIT_TEST(TestSerializeRawDoubleVec);
    CPPUNIT_TEST(TestSerializeRawDoubleMat);

    CPPUNIT_TEST(TestSerializeRawFixedSizeDouble6);
    CPPUNIT_TEST(TestSerializeRawFixedSizeInt6);

    CPPUNIT_TEST_SUITE_END();
    
public:
    void setUp(void) {}
    
    void tearDown(void) {}
    
    /*! Test the SerializeRaw method */
    template <class _elementType> void TestSerializeRaw(_elementType & initial);
    void TestSerializeRawDoubleQuat(void);
    void TestSerializeRawDoubleQuatRot3(void);
    void TestSerializeRawDoubleAxAnRot3(void);
    void TestSerializeRawDoubleRodRot3(void);
    void TestSerializeRawDoubleMatRot3(void);
    void TestSerializeRawDoubleQuatFrm3(void);
    void TestSerializeRawDoubleMatFrm3(void);

    void TestSerializeRawDoubleVec(void);
    void TestSerializeRawDoubleMat(void);

    void TestSerializeRawFixedSizeDouble6(void);
    void TestSerializeRawFixedSizeInt6(void);

};


CPPUNIT_TEST_SUITE_REGISTRATION(mtsSerializationTest);

