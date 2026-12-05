// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2018-04-13
//
// Copyright (c) 2018 Johns Hopkins University

#include "cmnPrintfTest.h"

#include <cisstCommon/cmnPrintf.h>

void cmnPrintfTest::TestSimpleFormat(void)
{
    std::stringstream output;
    output << cmnPrintf("One (%d), two and a half (%f), text (%s)")
           << 1 << 2.5 << "text-input";
    CPPUNIT_ASSERT_EQUAL(std::string("One (1), two and a half (2.500000), text (text-input)"),
                         output.str());
}
