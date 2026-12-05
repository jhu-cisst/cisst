// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-06-11
//
// Copyright (c) 2009 Johns Hopkins University

#include "mtsMacrosTestClasses.h"

CMN_IMPLEMENT_SERVICES(mtsMacrosTestClassA);
CMN_IMPLEMENT_SERVICES(mtsMacrosTestClassBProxy);

size_t mtsMacrosTestClassB::DefaultConstructorCalls = 0;
size_t mtsMacrosTestClassB::DestructorCalls = 0;
size_t mtsMacrosTestClassB::CopyConstructorCalls = 0;

mtsMacrosTestClassB::mtsMacrosTestClassB(void) {
    DefaultConstructorCalls++;
}

mtsMacrosTestClassB::mtsMacrosTestClassB(const mtsMacrosTestClassB & other) {
    this->Value = other.Value;
    CopyConstructorCalls++;
}

mtsMacrosTestClassB::~mtsMacrosTestClassB() {
    DestructorCalls++;
}

void mtsMacrosTestClassB::ResetAllCounters(void) {
    DefaultConstructorCalls = 0;
    DestructorCalls = 0;
    CopyConstructorCalls = 0;
}
