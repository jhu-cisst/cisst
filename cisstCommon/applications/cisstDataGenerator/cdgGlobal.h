// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2024 Johns Hopkins University

#ifndef _cdgGlobal_h
#define _cdgGlobal_h

#include <iostream>
#include <vector>

#include "cdgClass.h"
#include "cdgEnum.h"
#include "cdgInline.h"

class cdgGlobal: public cdgScope
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    typedef std::vector<cdgInline *> CodesType;
    CodesType CodeCodes;

    /*! List of classes.  Corresponds to keyword "class" in
      cisst data description file. */
    typedef std::vector<cdgClass *> ClassesType;
    ClassesType Classes;

    /*! List of enums.  Corresponds to keyword "enum" in
      cisst data description file. */
    typedef std::vector<cdgEnum *> EnumsType;
    EnumsType Enums;

public:
    cdgGlobal(size_t lineNumber);
    cdgScope::Type GetScope(void) const override;
    std::shared_ptr<cdgScope> Create(size_t lineNumber) const override;
    bool SetValue(const std::string & keyword, const std::string & value,
                  std::string & errorMessage);
    bool Validate(std::string & errorMessage) override;
    void GenerateIncludes(std::ostream & output) const override;
    void GenerateHeader(std::ostream & output) const override;
    void GenerateCode(std::ostream & output) const override;
    void GeneratePython(std::ostream & output) const override;

private:
    cdgGlobal(void); // make sure constructor with line number is always used.
};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgGlobal);

#endif // _cdgGlobal_h
