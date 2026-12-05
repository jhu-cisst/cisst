// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-02-20
//
// Copyright (c) 2010 Johns Hopkins University

%module cisstMultiTaskPythonTestPython

// Following needed to define ptrdiff_t
%include "std_common.i"

%import "cisstMultiTask/cisstMultiTask.i"


%header %{
#include <cisstMultiTask/mtsPython.h>
#include "mtsPeriodicTaskTest.h"
%}

%include "mtsPeriodicTaskTest.h"
