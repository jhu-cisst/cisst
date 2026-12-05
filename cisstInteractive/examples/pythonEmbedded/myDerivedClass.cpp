// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2011 Johns Hopkins University

#include "myDerivedClass.h"

CMN_IMPLEMENT_SERVICES(myDerivedClass);

myDerivedClass::myDerivedClass(void) {
    this->FixedSizeVectorMember.setRandom();
    this->DynamicVectorMember = Eigen::VectorXd::Random(5);
}
