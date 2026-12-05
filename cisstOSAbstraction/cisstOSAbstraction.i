// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2008-01-17
//
// Copyright (c) 2006-2025 Johns Hopkins University

%module cisstOSAbstractionPython

%include "std_string.i"
%include "std_vector.i"
%include "std_map.i"
%include "std_pair.i"
%include "std_streambuf.i"
%include "std_iostream.i"

%include "swigrun.i"

%import "cisstConfig.h"

%import "cisstCommon/cisstCommon.i"

%header %{
#include <cisstOSAbstraction/osaPython.h>
%}

// Generate parameter documentation for IRE
%feature("autodoc", "1");

#define CISST_EXPORT
#define CISST_DEPRECATED

%include "cisstOSAbstraction/osaTimeServer.h"
%include "cisstOSAbstraction/osaSerialPort.h"
%include "cisstOSAbstraction/osaDynamicLoader.h"
