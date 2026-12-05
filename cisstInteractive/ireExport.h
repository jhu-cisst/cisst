// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-06-20
//
// Copyright (c) 2005-2007 Johns Hopkins University

/*! \file
    \brief Macros to export the symbols of cisstInteractive (in a Dll).
*/

// check if this module is build as a DLL
#ifdef cisstInteractive_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif

// include common defines
#include <cisstCommon/cmnExportMacros.h>

// avoid impact on other modules
#undef CISST_THIS_LIBRARY_AS_DLL

