// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-06-11
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include <cisstCommon/cmnConstants.h>

#include "mtsMacrosTest.h"
#include "mtsMacrosTestClasses.h"

void mtsMacrosTest::TestMTS_DECLARE_MEMBER_AND_ACCESSORS(void)
{
    mtsMacrosTestClass object;
    double placeHolder;
    const double constant = 4321.45689;
    object.SetValue(constant);
    CPPUNIT_ASSERT(object.Value() == constant);
    const double constant1 = constant + 10;
    object.Value() = constant1;
    object.GetValue(placeHolder);
    CPPUNIT_ASSERT(placeHolder == constant1);
}
