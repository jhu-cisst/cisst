// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-11-17
//
// Copyright (c) 2009 Johns Hopkins University

#include "cmnRequiresDeepCopyTest.h"

#include <cisstCommon/cmnRequiresDeepCopy.h>

void cmnRequiresDeepCopyTest::TestNativesTypes(void) {
    // use this to verify default
    CPPUNIT_ASSERT(cmnRequiresDeepCopy<std::string>());

    // verify some template specializations
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<float>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<double>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<long double>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<bool>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<char>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<unsigned char>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<short>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<unsigned short>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<int>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<unsigned int>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<long long int>());
    CPPUNIT_ASSERT(!cmnRequiresDeepCopy<unsigned long long int>());
}
