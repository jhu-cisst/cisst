// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2023 Johns Hopkins University

#ifndef _cdgClass_h
#define _cdgClass_h

#include <iostream>
#include <vector>

#include "cdgScope.h"
#include "cdgBaseClass.h"
#include "cdgMember.h"
#include "cdgTypedef.h"
#include "cdgEnum.h"

/*

 */

class cdgClass: public cdgScope
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    /*! List of header files to include.  Corresponds to keyword
      "include" in cisst data description file. */
    //    typedef std::vector<std::string> IncludesType;
    //    IncludesType Includes;

    /*! List of typedefs.  Corresponds to keyword "typedef" in cisst
      data description file.  Typedef are reproduced in the
      generated code and can be used to defined types with spaced in
      their names (e.g "unsigned int", "std::vector<std::vector<int>
      >"). */
    //@{
    typedef std::vector<cdgTypedef *> TypedefsType;
    TypedefsType Typedefs;
    //@}

    /*! List of data members.  Corresponds to keyword "member" in
      cisst data description file. */
    typedef std::vector<cdgMember *> MembersType;
    MembersType Members;

    typedef std::vector<cdgBaseClass *> BaseClassesType;
    BaseClassesType BaseClasses;

    typedef std::vector<cdgEnum *> EnumsType;
    EnumsType Enums;

public:
    cdgClass(size_t lineNumber);
    cdgScope::Type GetScope(void) const override;
    std::shared_ptr<cdgScope> Create(size_t lineNumber) const override;
    bool Validate(std::string & errorMessage) override;
    void GenerateHeader(std::ostream & outputStream) const override;
    void GenerateCode(std::ostream & outputStream) const override;
    void GeneratePython(std::ostream & outputStream) const override;

protected:

    void GenerateStandardMethodsHeader(std::ostream & outputStream) const;
    void GenerateConstructorsCode(std::ostream & outputStream) const;
    void GenerateMethodSerializeRawCode(std::ostream & outputStream) const;
    void GenerateMethodDeSerializeRawCode(std::ostream & outputStream) const;
    void GenerateMethodToStreamCode(std::ostream & outputStream) const;
    void GenerateMethodToStreamRawCode(std::ostream & outputStream) const;
    void GenerateStandardFunctionsHeader(std::ostream & outputStream) const;
    void GenerateStandardFunctionsCode(std::ostream & outputStream) const;

    void GenerateDataMethodsHeader(std::ostream & outputStream) const;
    void GenerateDataFunctionsHeader(std::ostream & outputStream) const;
    void GenerateDataFunctionsCode(std::ostream & outputStream) const;

    std::string ClassWithNamespace(void) const;
    std::string SkipIfEmpty(const std::string & code) const;
    std::string CMN_UNUSED_wrapped(const std::string & parameter) const;

private:
    cdgClass(void); // make sure constructor with line number is always used.
};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgClass);

#endif // _cdgClass_h
