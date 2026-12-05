// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-03-29
//
// Copyright (c) 2004-2025 Johns Hopkins University

%module cisstVectorPython

%include <std_string.i>
%include <std_except.i>
%include <std_vector.i>

%import "cisstCommon/cisstCommon.i"

%header %{
#include <cisstVector/vctPython.h>
%}

%ignore *::operator[]; // We define __setitem__ and __getitem__
%ignore *::operator=; // Just to avoid warnings

// Generate parameter documentation for IRE
%feature("autodoc", "1");

// The traits are used everywhere
%include "cisstVector/vctContainerTraits.h"

%include "cisstVector/vctDynamicVectorTypemaps.i"
%include "cisstVector/vctDynamicMatrixTypemaps.i"
%include "cisstVector/vctDynamicNArrayTypemaps.i"

%include "cisstVector/vctFixedSizeVectorTypemaps.i"
%include "cisstVector/vctFixedSizeMatrixTypemaps.i"

%include "cisstVector/vctFrame.i"

%include "cisstVector/vctEulerRotation3.i"
