// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2014 Johns Hopkins University

#include <iostream>

#include <cisstCommon/cmnCommandLineOptions.h>
#include <cisstCommon/cmnLog.h>
#include "cdgFile.h"


int main(int argc, char* argv[])
{
    // Do not create cisstLog.txt in build directories during code generation
    cmnLog::SetDefaultLogFileName("");
    cmnLog::AddStdErr(spdlog::level::warn);
    auto logger = cmnLog::GetLogger("cisstDataGenerator");

    cmnCommandLineOptions options;
    std::string inputName;
    options.AddOptionOneValue("i", "input", "input file",
                              cmnCommandLineOptions::REQUIRED_OPTION, &inputName);
    std::string headerDir;
    options.AddOptionOneValue("d", "header-directory", "destination directory for generated header file",
                              cmnCommandLineOptions::REQUIRED_OPTION, &headerDir);
    std::string headerName;
    options.AddOptionOneValue("h", "header-file", "generated header filename, can contain a subdirectory (e.g. dir/file.h)",
                              cmnCommandLineOptions::REQUIRED_OPTION, &headerName);
    std::string codeDir;
    options.AddOptionOneValue("D", "code-directory", "destination directory for generated code file",
                              cmnCommandLineOptions::REQUIRED_OPTION, &codeDir);
    std::string codeName;
    options.AddOptionOneValue("c", "code-file", "generated code filename",
                              cmnCommandLineOptions::REQUIRED_OPTION, &codeName);
    std::string pythonFile;
    options.AddOptionOneValue("p", "python-file", "generated pybind11 C++ binding file",
                              cmnCommandLineOptions::OPTIONAL_OPTION, &pythonFile);

    options.AddOptionNoValue("v", "verbose", "verbose output");

    options.AddOptionNoValue("s", "syntax-only", "display the data description syntax and exit", cmnCommandLineOptions::SQUASH_REQUIRED_OPTION);

    std::string errorMessage;
    if (!options.Parse(argc, argv, errorMessage)) {
        logger->error("{}", errorMessage);
        options.PrintUsage(std::cerr);
        return -1;
    }

    cdgFile file;
    if (options.IsSet("syntax-only")) {
        file.DisplaySyntax(std::cout);
        exit(1);
    }

    const bool verbose = options.IsSet("verbose");
    if (verbose) {
        cmnLog::AddStdOut(spdlog::level::info);
        logger->set_level(spdlog::level::info);
    }

    std::string headerFull = headerDir + "/" + headerName;
    std::string codeFull = codeDir + "/" + codeName;

    logger->info("generating {} and {} from {}", headerFull, codeFull, inputName);

    file.SetHeader(headerName);
    std::ifstream input(inputName.c_str());
    bool parseSucceeded;
    if (input.is_open()) {
        parseSucceeded = file.ParseFile(input, inputName);
        input.close();
        if (!parseSucceeded) {
            logger->error("failed to parse file \"{}\"", inputName);
            return -1;
        }
        logger->info("parse succeeded");
    } else {
        logger->error("can't open file (read mode) \"{}\"", inputName);
        return -1;
    }

    if (!file.Validate(errorMessage)) {
        logger->error("validation failed: {}", errorMessage);
        return -1;
    }

    std::ofstream header(headerFull.c_str());
    if (header.is_open()) {
        logger->info("generating header file \"{}\"", headerFull);
        file.GenerateHeader(header);
        header.close();
    } else {
        logger->error("can't open file (write) \"{}\"", headerFull);
        return -1;
    }

    std::ofstream code(codeFull.c_str());
    if (code.is_open()) {
        logger->info("generating code file \"{}\"", codeFull);
        file.GenerateCode(code);
        code.close();
    } else {
        logger->error("can't open file (write) \"{}\"", codeFull);
        return -1;
    }

    if (options.IsSet("python-file")) {
        std::ofstream python(pythonFile.c_str());
        if (python.is_open()) {
            logger->info("generating python binding file \"{}\"", pythonFile);
            file.GeneratePython(python);
            python.close();
        } else {
            logger->error("can't open file (write) \"{}\"", pythonFile);
            return -1;
        }
    }

    return 0;
}
