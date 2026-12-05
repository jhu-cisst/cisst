// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2006-10-27
//
// Copyright (c) 2006-2007 Johns Hopkins University

#include "cmnClassRegisterTestDynamic.h"


CMN_IMPLEMENT_SERVICES(dynamicAllInline);
CMN_IMPLEMENT_SERVICES(dynamicNoInline);


dynamicNoInline::dynamicNoInline(void) {}

std::string
dynamicNoInline::Name(void) const {
    return this->Services()->GetName();
}

