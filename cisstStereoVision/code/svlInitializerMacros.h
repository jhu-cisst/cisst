// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2011
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _svlInitializerMacros_h
#define _svlInitializerMacros_h

// The "delete new" construct is currently used to ensure that the SVL components
// are added to the class register. Other approaches may be more efficient, such as:
//     (A *)0
//     A::ClassServices()->GetName()
//#define SVL_INITIALIZE(A) delete new A
#define SVL_INITIALIZE(A) A::ClassServices()

#endif // _svlInitializerMacros_h

