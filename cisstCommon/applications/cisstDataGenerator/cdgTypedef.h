// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2023 Johns Hopkins University

#ifndef _cdgTypedef_h
#define _cdgTypedef_h

#include "cdgScope.h"

class cdgTypedef: public cdgScope {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    friend class cdgData;
    friend class cdgFile;

public:
    cdgTypedef(size_t lineNumber);
    cdgScope::Type GetScope(void) const override;
    std::shared_ptr<cdgScope> Create(size_t lineNumber) const override;
    bool Validate(std::string & errorMessage) override;
    void GenerateHeader(std::ostream & outputStream) const override;
    void GenerateCode(std::ostream & CMN_UNUSED(outputStream)) const override {};

private:
    cdgTypedef(void); // make sure constructor with line number is always used.
};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgTypedef);

#endif // _cdgTypedef_h
