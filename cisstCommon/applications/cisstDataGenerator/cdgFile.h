// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2013 Johns Hopkins University

#ifndef _cdgFile_h
#define _cdgFile_h

#include <iostream>
#include <memory>
#include <vector>

#include "cdgGlobal.h"

class cdgFile {
private:
    std::shared_ptr<cdgGlobal> Global;

public:
    void SetHeader(const std::string & header);

    bool ParseFile(std::ifstream & input,
                   const std::string & filename);
    bool Validate(std::string & errorMessage);
    void GenerateHeader(std::ostream & outputStream) const;
    void GenerateCode(std::ostream & outputStream) const;
    void GeneratePython(std::ostream & outputStream) const;
    void DisplaySyntax(std::ostream & outputStream) const;

protected:
    static void RemoveTrailingSpaces(std::string & value);
    void GenerateMessage(std::ostream & outputStream) const;

    std::string Filename;
    std::string Header;
    std::string HeaderGuard;
};

#endif // _cdgFile_h
