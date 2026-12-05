// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2001-11-04
//
// Copyright (c) 2001-2007 Johns Hopkins University

/*! \file
    \brief Macros to export the symbols of cisst3DUserInterfaceBehaviors
*/

// check if this module is build as a DLL
#ifdef ui3ExBehaviors_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif

// include common defines
#include <cisstCommon/cmnExportMacros.h>

// avoid impact on other modules
#undef CISST_THIS_LIBRARY_AS_DLL

