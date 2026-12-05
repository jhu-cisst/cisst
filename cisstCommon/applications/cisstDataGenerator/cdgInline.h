// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2023 Johns Hopkins University

#ifndef _cdgInline_h
#define _cdgInline_h

#include <iostream>
#include <vector>

#include "cdgScope.h"

class cdgInline: public cdgScope
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    friend class cdgGlobal;
    friend class cdgClass;

public:
    typedef enum {CDG_INLINE_HEADER, CDG_INLINE_CODE} InlineType;
    cdgInline(size_t lineNumber, InlineType type);
    cdgScope::Type GetScope(void) const override;
    std::shared_ptr<cdgScope> Create(size_t lineNumber) const override;
    bool Validate(std::string & errorMessage) override;
    void GenerateHeader(std::ostream & outputStream) const override;
    void GenerateCode(std::ostream & outputStream) const override;

protected:
    InlineType Type;

private:
    cdgInline(void); // make sure constructor with line number is always used.

};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgInline);

#endif // _cdgInline_h
