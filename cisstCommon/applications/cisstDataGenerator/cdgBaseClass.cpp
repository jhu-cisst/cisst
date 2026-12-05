// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2018 Johns Hopkins University

#include "cdgBaseClass.h"

CMN_IMPLEMENT_SERVICES(cdgBaseClass);


cdgBaseClass::cdgBaseClass(size_t lineNumber):
    cdgScope("base-class", lineNumber)
{
    cdgField * field;
    field = this->AddField("type", "", true,
                           "C++ type for the base class, e.g. cmnGenericObject");
    CMN_ASSERT(field);

    field = this->AddField("visibility", "public", false,
                           "determines if the base class should be public, ...");
    CMN_ASSERT(field);
    field->AddPossibleValue("public");
    field->AddPossibleValue("private");
    field->AddPossibleValue("protected");

    field = this->AddField("is-data", "true", false,
                           "indicates if the base class is a cisst data type itself");
    CMN_ASSERT(field);
    field->AddPossibleValue("true");
    field->AddPossibleValue("false");

    this->AddKnownScope(*this);
}


cdgScope::Type cdgBaseClass::GetScope(void) const
{
    return cdgScope::CDG_BASECLASS;
}


std::shared_ptr<cdgScope> cdgBaseClass::Create(size_t lineNumber) const
{
    return std::make_shared<cdgBaseClass>(lineNumber);
}


bool cdgBaseClass::Validate(std::string & CMN_UNUSED(errorMessage))
{
    return true;
}


void cdgBaseClass::GenerateHeaderInheritance(std::ostream & outputStream) const
{
    outputStream << this->GetFieldValue("visibility") << " " << this->GetFieldValue("type");
}


void cdgBaseClass::GenerateHeader(std::ostream & CMN_UNUSED(outputStream)) const
{
}


void cdgBaseClass::GenerateCode(std::ostream & CMN_UNUSED(outputStream)) const
{
}
