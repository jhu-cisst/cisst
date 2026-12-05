// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2023 Johns Hopkins University

#ifndef _cdgMember_h
#define _cdgMember_h

#include "cdgScope.h"

class cdgMember: public cdgScope
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    friend class cdgFile;
    friend class cdgClass;

    bool UsesClassTypedef;
    std::string ClassName;

    // for C array types, e.g.  double data[10]
    bool IsCArray;
    std::string CArraySize; // [10]
    std::string CArrayType; // double
    size_t CArrayDimension;

public:
    cdgMember(size_t lineNumber);
    cdgScope::Type GetScope(void) const override;
    std::shared_ptr<cdgScope> Create(size_t lineNumber) const override;
    bool Validate(std::string & errorMessage) override;
    void GenerateHeader(std::ostream & outputStream) const override;
    void GenerateCode(std::ostream & outputStream) const override;
    void GeneratePython(std::ostream & outputStream) const override;

    std::string MemberName; // name used internally

private:
    cdgMember(void); // make sure constructor with line number is always used.
};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgMember);

#endif // _cdgMember_h
