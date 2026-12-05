// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2005-12-21
//
// Copyright (c) 2005-2007 Johns Hopkins University

%module SineGeneratorPython

%mutable;

%header %{
    #include "cisstCommon/cmnPython.h"
    #include "SineGenerator.h"
%}


%import "cisstCommon/cisstCommon.i"

%include "SineGenerator.h"

