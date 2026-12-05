// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2013 Johns Hopkins University

#ifndef _cdgField_h
#define _cdgField_h


#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnClassRegisterMacros.h>

#include <string>
#include <vector>

class cdgField: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    cdgField(const std::string & keyword, const std::string & defaultValue, const bool required, const std::string & description);

    void AddPossibleValue(const std::string & possibleValue);
    const std::string & GetValue(void) const;
    bool SetValue(const std::string & value, std::string & errorMessage, const bool & allowOverwrite = false);
    bool IsValid(std::string & errorMessage) const;
    void FillInDefaults(void);
    void DisplaySyntax(std::ostream & outputStream, size_t offsetSize) const;

protected:
    std::string Keyword;
    std::string Value;
    std::string Default;
    bool Required;
    std::string Description;
    typedef std::vector<std::string> ValuesContainer;
    ValuesContainer PossibleValues;

private:
    cdgField();
};

CMN_DECLARE_SERVICES_INSTANTIATION(cdgField);

#endif // _cdgField_h
