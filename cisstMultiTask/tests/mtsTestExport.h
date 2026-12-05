// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-06-17
//
// Copyright (c) 2005-2011 Johns Hopkins University

/*! \file
    \brief Rules of exporting.
*/

// check if this module is build as a DLL
#ifdef cisstMultiTaskTestsLib_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif

// include common defines
#include <cisstCommon/cmnExportMacros.h>

// avoid impact on other modules
#undef CISST_THIS_LIBRARY_AS_DLL

