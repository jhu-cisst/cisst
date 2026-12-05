// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2006-10-27
//
// Copyright (c) 2006-2007 Johns Hopkins University

#include "cmnClassRegisterTestStatic.h"


CMN_IMPLEMENT_SERVICES(staticAllInline);
CMN_IMPLEMENT_SERVICES(staticNoInline);


staticNoInline::staticNoInline(void) {}

std::string
staticNoInline::Name(void) const {
    return this->Services()->GetName();
}

