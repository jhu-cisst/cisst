// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2024 Johns Hopkins University

#include "cdgGlobal.h"

CMN_IMPLEMENT_SERVICES(cdgGlobal);


cdgGlobal::cdgGlobal(size_t lineNumber):
    cdgScope("global", lineNumber)
{
    this->AddKnownScope(*this);

    cdgClass newClass(0);
    this->AddSubScope(newClass);

    cdgEnum newEnum(0);
    this->AddSubScope(newEnum);

    cdgInline newInline(0, cdgInline::CDG_INLINE_HEADER);
    this->AddSubScope(newInline);

    cdgInline newCode(0, cdgInline::CDG_INLINE_CODE);
    this->AddSubScope(newCode);
}


cdgScope::Type cdgGlobal::GetScope(void) const
{
    return cdgScope::CDG_GLOBAL;
}


std::shared_ptr<cdgScope> cdgGlobal::Create(size_t lineNumber) const
{
    return std::make_shared<cdgGlobal>(lineNumber);
}


bool cdgGlobal::Validate(std::string & CMN_UNUSED(errorMessage))
{
    for (const auto& item : Scopes) {
        cdgEnum* enum_ptr = dynamic_cast<cdgEnum*>(item.get());

        if (enum_ptr) {
            Enums.push_back(enum_ptr);
        }
    }

    return true;
}


bool cdgGlobal::SetValue(const std::string & keyword,
                         const std::string & CMN_UNUSED(value),
                         std::string & errorMessage)
{
    errorMessage = "unhandled keyword \"" + keyword + "\"";
    return false;
}


void cdgGlobal::GenerateIncludes(std::ostream & outputStream) const
{
    size_t index;
    GenerateLineComment(outputStream);
    for (index = 0; index < Scopes.size(); index++) {
        Scopes[index]->GenerateIncludes(outputStream);
        outputStream << std::endl;
    }

    // check for includes for mts-proxy
    bool needsIncludes = false;
    for (index = 0; index < Scopes.size(); index++) {
        const std::string mtsProxy = Scopes[index]->GetFieldValue("mts-proxy");
        // includes for mts proxy
        if ((mtsProxy == "true") || (mtsProxy == "declaration-only")) {
            needsIncludes = true;
        }
    }
    if (needsIncludes) {
        outputStream << std::endl
                     << "// for mts-proxy " << std::endl
                     << "#include <cisstCommon/cmnClassServices.h>" << std::endl
                     << "#include <cisstCommon/cmnClassRegisterMacros.h>" << std::endl
                     << "#include <cisstMultiTask/mtsGenericObjectProxy.h>" << std::endl
                     << std::endl;
    }
}


void cdgGlobal::GenerateHeader(std::ostream & outputStream) const
{
    size_t index;
    GenerateLineComment(outputStream);
    for (index = 0; index < Scopes.size(); index++) {
        Scopes[index]->GenerateHeader(outputStream);
        outputStream << std::endl;
    }
}


void cdgGlobal::GenerateCode(std::ostream & outputStream) const
{
    size_t index;
    GenerateLineComment(outputStream);
    for (index = 0; index < Scopes.size(); index++) {
        Scopes[index]->GenerateCode(outputStream);
        outputStream << std::endl;
    }
    for (index = 0; index < Enums.size(); index++) {
        Enums[index]->GenerateDataFunctionsCode(outputStream);
        outputStream << std::endl;
    }
}


void cdgGlobal::GeneratePython(std::ostream & outputStream) const
{
    for (size_t index = 0; index < Scopes.size(); index++) {
        Scopes[index]->GeneratePython(outputStream);
    }
}
