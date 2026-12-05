// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2007 Johns Hopkins University

%module myReDerivedClassPython

%header %{
    #include "cisstCommon/cmnPython.h"
    #include "cisstVector/vctPython.h"
    #include "myReDerivedClass.h"
%}

%init %{
    import_array() // numpy initialization
%}

%include "std_string.i"

%import "cisstCommon/cisstCommon.i"
%import "cisstVector/cisstVector.i"

%import "myDerivedClassPython.i"

%include "myReDerivedClass.h"

