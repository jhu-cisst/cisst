// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ofri Sadowsky
// Created on: 2003-11-10
//
// Copyright (c) 2003-2026 Johns Hopkins University

#ifndef _cisstTestParameters_h
#define _cisstTestParameters_h


#include <string>
#include <list>
#include <iostream>


class cisstTestParameters
{
public:
    typedef enum { PRINT_HELP, RUN_TESTS, LIST_TESTS, GENERATE_CTEST_FILE, RUN_AND_LIST_TESTS } TestRunModeType; 
    typedef std::list<std::string> TestNameContainerType;
private:
    TestNameContainerType TestNames;
    int NumTestInstances;
    int NumTestIterations;
    TestRunModeType TestRunMode;
    std::string ProgramName;
    bool Verbose;

public:
    cisstTestParameters():
        TestNames(),
        NumTestInstances(1),
        NumTestIterations(1),
        TestRunMode(PRINT_HELP),
        Verbose(false)
    {}

    void ParseCmdLine(int argc, const char * argv[]);

    const TestNameContainerType & GetTestNames() const
    {
        return TestNames;
    }

    TestRunModeType GetTestRunMode() const
    {
        return TestRunMode;
    }

    int GetNumInstances() const
    {
        return NumTestInstances;
    }

    int GetNumIterations() const
    {
        return NumTestIterations;
    }

    std::string GetProgramName(void) const {
        return ProgramName;
    }

    bool GetVerbose(void) const {
        return Verbose;
    }

    static int PrintHelp(const char * programName);
};


#endif // _cisstTestParameters_h

