// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Jonathan Kriss, Anton Deguet
// Created on: 2010
//
// Copyright (c) 2010 Johns Hopkins University

#include <string>
#include <iostream>
#include <fstream>
#include <ccgParser.h>

int main(int argc, char* argv[])
{
    if (argc != 3) {
        std::cout << "Error, " << argv[0]
                  << " takes 2 arguments, input and output files"
                  << std::endl;
        return -1;
    }
    std::string input = argv[1];
    std::string output = argv[2];

    cmnLogger::AddChannel(std::cout);

    ccgParser * parser = new ccgParser(input);
    std::ifstream fin;
    fin.open(argv[1]);
    std::string s;

    if(!parser->ParseFile()) {
        std::cout << "An error occurred while parsing: " << input << std::endl;
    }

    parser->GenerateCode(output);

    fin.close();
}
