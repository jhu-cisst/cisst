// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2024 Johns Hopkins University

#ifndef _cdgEnum_h
#define _cdgEnum_h

#include "cdgScope.h"

class cdgEnum: public cdgScope
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    friend class cdgFile;
    friend class cdgClass;

    std::string ClassName;

public:
    cdgEnum(size_t lineNumber);
    cdgScope::Type GetScope(void) const override;
    std::shared_ptr<cdgScope> Create(size_t lineNumber) const override;
    bool Validate(std::string & errorMessage) override;
    void GenerateHeader(std::ostream & outputStream) const override;
    void GenerateCode(std::ostream & outputStream) const override;
    void GeneratePython(std::ostream & outputStream) const override;

    void GenerateDataFunctionsHeader(std::ostream & outputStream, const std::string & attribute) const;
    void GenerateDataFunctionsCode(std::ostream & outputStream) const;

private:
    cdgEnum(void); // make sure constructor with line number is always used.
};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgEnum);

#endif // _cdgEnum_h
