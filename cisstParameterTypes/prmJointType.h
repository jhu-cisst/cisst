// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2008-04-08
//
// Copyright (c) 2024 Johns Hopkins University

/*!
  \file
  \brief For backward compatibility, cmnJointType should be used instead
*/


#ifndef _prmJointType_h
#define _prmJointType_h

#include <cisstCommon/cmnJointType.h>

typedef cmnJointType prmJointType;

#define PRM_JOINT_UNDEFINED CMN_JOINT_UNDEFINED
#define PRM_JOINT_PRISMATIC CMN_JOINT_PRISMATIC
#define PRM_JOINT_REVOLUTE  CMN_JOINT_REVOLUTE
#define PRM_JOINT_INACTIVE  CMN_JOINT_INACTIVE

#define prmJointTypeToFactor cmnJointTypeToFactor

#endif  // _prmJointType_h
