// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2018-05-10
//
// Copyright (c) 2018 Johns Hopkins University

#include <cisstCommon/cmnThrow.h>

class cmnThrowPythonTest
{
public:

    cmnThrowPythonTest()
    {}

    void ThisWillThrowRuntimeError(void) CISST_THROW(std::runtime_error) {
        throw(std::runtime_error("std::runtime_error from cmnThrowPythonTest"));
    }

    void ThisWillThrowLogicError(void) CISST_THROW(std::logic_error) {
        throw(std::logic_error("std::logic_error from cmnThrowPythonTest"));
    }

    void ThisWillThrowWithoutSpecification(void) {
        throw(std::runtime_error("std::runtime_error without specification"));
    }
};
