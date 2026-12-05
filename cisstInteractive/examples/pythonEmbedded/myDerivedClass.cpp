// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2011 Johns Hopkins University

#include "myDerivedClass.h"
#include <cisstVector/vctRandom.h>

CMN_IMPLEMENT_SERVICES(myDerivedClass);


myDerivedClass::myDerivedClass(void) {
    vctRandom(this->FixedSizeVectorMember, 5.0, 10.0);
    this->DynamicVectorMember.SetSize(5);
    vctRandom(this->DynamicVectorMember, 0.0, 5.0);
}
