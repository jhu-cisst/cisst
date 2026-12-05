// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Simon Leonard
// Created on: 2005-11-24
//
// Copyright (c) 2005-2023 Johns Hopkins University

/*!
  \file
*/


#ifndef _nmrNetlib_h
#define _nmrNetlib_h

#include <cisstNumerical/nmrConfig.h>

#if CISST_HAS_CISSTNETLIB

#define CISST_HAS_NETLIB
#include <cisstNetlib.h>

/*! Check if cisstNetlib has a version, i.e. it has for versions
  greater or equal to 2.  In Version 2 we introduced typedefs to make
  sure we use the correct Fortran types. */
#ifndef cisstNetlib_VERSION
typedef long int CISSTNETLIB_INTEGER;
typedef long int CISSTNETLIB_LOGICAL;
typedef float CISSTNETLIB_FLOAT;
typedef double CISSTNETLIB_DOUBLE;
#endif // CISSTNETLIB_VERSION

// for backward compatibility
#ifndef CISSTNETLIB_VERSION
#define CISSTNETLIB_VERSION cisstNetlib_VERSION
#endif
#ifndef CISSTNETLIB_VERSION_MAJOR
#define CISSTNETLIB_VERSION_MAJOR cisstNetlib_VERSION_MAJOR
#endif

#endif // CISST_HAS_CISSTNETLIB

#endif // _nmrNetlib_h
