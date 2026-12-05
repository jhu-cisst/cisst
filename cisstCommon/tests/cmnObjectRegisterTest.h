// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include "cisstCommon/cmnObjectRegister.h"


class myObjectRegisterObject: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 public:
    int flag;
};
CMN_DECLARE_SERVICES_INSTANTIATION(myObjectRegisterObject);


class cmnObjectRegisterTest : public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnObjectRegisterTest);
    CPPUNIT_TEST(TestRegistration);
    CPPUNIT_TEST_SUITE_END();
    
 public:
    void setUp(void) {
    }
    
    void tearDown(void) {
    }
    
    /*! Test the class registration */
    void TestRegistration(void);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnObjectRegisterTest);

