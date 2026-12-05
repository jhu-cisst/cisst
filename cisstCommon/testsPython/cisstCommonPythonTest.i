// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2018-05-10
//
// Copyright (c) 2018 Johns Hopkins University

%module cisstCommonPythonTestPython

%include "cisstCommon/cisstCommon.i"


%header %{
    // Put header files here
    #include <cisstCommon/cmnPython.h>
    #include "cmnThrowPythonTest.h"
%}

%include "cmnThrowPythonTest.h"
