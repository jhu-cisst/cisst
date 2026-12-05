// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-04-08
//
// Copyright (c) 2007-2009 Johns Hopkins University

#include "classes.h"
#include <cisstCommon/cmnSerializer.h>
#include <cisstCommon/cmnDeSerializer.h>

CMN_IMPLEMENT_SERVICES(classA);

void classA::SerializeRaw(std::ostream & outputStream) const {
    cmnSerializeRaw(outputStream, this->Value);
}

void classA::DeSerializeRaw(std::istream & inputStream) {
    cmnDeSerializeRaw(inputStream, this->Value);
}



CMN_IMPLEMENT_SERVICES(classB);

void classB::SerializeRaw(std::ostream & outputStream) const {
    cmnSerializeRaw(outputStream, this->Value);
}

void classB::DeSerializeRaw(std::istream & inputStream) {
    cmnDeSerializeRaw(inputStream, this->Value);
}

