// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2001-11-04
//
// Copyright (c) 2001-2010 Johns Hopkins University

/*! \file
    \brief Macros to export the symbols of cisstCommonQt (in a Dll).
*/

// check if this module is build as a DLL
#ifdef cisstCommonQt_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif

// include common defines
#include <cisstCommon/cmnExportMacros.h>

// avoid impact on other modules
#undef CISST_THIS_LIBRARY_AS_DLL

