// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2019 Johns Hopkins University

#include "cdgTypedef.h"

CMN_IMPLEMENT_SERVICES(cdgTypedef);


cdgTypedef::cdgTypedef(size_t lineNumber):
    cdgScope("typedef", lineNumber)
{
#if CMN_ASSERT_IS_DEFINED
    cdgField * field;
    field =
#endif
        this->AddField("name", "", true,
                       "name of the new type defined");
    CMN_ASSERT(field);

#if CMN_ASSERT_IS_DEFINED
    field =
#endif
        this->AddField("type", "", true,
                       "C/C++ type used to define the new type");
    CMN_ASSERT(field);

    this->AddKnownScope(*this);
}


cdgScope::Type cdgTypedef::GetScope(void) const
{
    return cdgScope::CDG_TYPEDEF;
}


std::shared_ptr<cdgScope> cdgTypedef::Create(size_t lineNumber) const
{
    return std::make_shared<cdgTypedef>(lineNumber);
}


bool cdgTypedef::Validate(std::string & CMN_UNUSED(errorMessage))
{
    return true;
}


void cdgTypedef::GenerateHeader(std::ostream & outputStream) const
{
    outputStream << "    typedef " << this->GetFieldValue("type") << " " << this->GetFieldValue("name") << ";" << std::endl;
}
