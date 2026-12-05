// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2003-09-15
//
// Copyright (c) 2003-2010 Johns Hopkins University

/*! \file
    \brief Macros to export the symbols of cisstVectorQt (in a Dll).
*/

// check if this module is build as a DLL
#ifdef cisstVectorQt_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif

// include common defines
#include <cisstCommon/cmnExportMacros.h>

// avoid impact on other modules
#undef CISST_THIS_LIBRARY_AS_DLL

