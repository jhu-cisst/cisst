// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-03
//
// Copyright (c) 2007-2026 Johns Hopkins University

/*!
  \file
  \brief Forward declarations for cisstParameterTypes
*/


#ifndef _prmForwardDeclarations_h
#define _prmForwardDeclarations_h

// motion enums
/*! Parameters type for command execution/completion behavior specification */
typedef enum Blocking {
    NO_WAIT,      /*! non blocking */
    WAIT_START,   /*! blocking until start, non preemptive */
    WAIT_FINISH   /*! blocking type  */
} prmBlocking;

#include <cisstCommon/cmnDataFunctionsEnumMacros.h>
#include <cisstCommon/cmnDataFunctionsEigen.h>

CMN_DATA_SPECIALIZATION_FOR_ENUM(Blocking, int);
#if CISST_HAS_JSON
CMN_DECLARE_DATA_FUNCTIONS_JSON_FOR_ENUM(Blocking);
#endif

// robot API types
class prmPositionCartesianGet;
class prmPositionCartesianSet;
class prmVelocityCartesianGet;
class prmVelocityCartesianSet;
class prmForceCartesianGet;
class prmForceCartesianSet;
class prmBaseFrame;

class prmPositionJointGet;
class prmPositionJointSet;
class prmVelocityJointGet;
class prmVelocityJointSet;

class prmEventButton;

#endif // _prmForwardDeclarations_h
