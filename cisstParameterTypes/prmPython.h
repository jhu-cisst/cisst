// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-11-08
//
// Copyright (c) 2009-2026 Johns Hopkins University

/*!
  \file
  \brief Header files from cisstParameterTypes required to compile the SWIG generated Python wrappers
 */
#pragma once

#ifndef _prmPython_h
#define _prmPython_h

#include <cisstCommon/cmnPython.h>
#include <cisstVector/vctPython.h>
#include <cisstMultiTask/mtsPython.h>

#include <cisstParameterTypes/prmEventButton.h>

#include <cisstParameterTypes/prmPositionCartesianGet.h>
#include <cisstParameterTypes/prmPositionCartesianSet.h>
#include <cisstParameterTypes/prmVelocityCartesianGet.h>
#include <cisstParameterTypes/prmVelocityCartesianSet.h>
#include <cisstParameterTypes/prmForceCartesianGet.h>
#include <cisstParameterTypes/prmForceCartesianSet.h>

#include <cisstParameterTypes/prmPositionJointGet.h>
#include <cisstParameterTypes/prmPositionJointSet.h>
#include <cisstParameterTypes/prmVelocityJointGet.h>
#include <cisstParameterTypes/prmVelocityJointSet.h>

#include "cisstParameterTypes/prmForceTorqueJointSet.h"
#include "cisstParameterTypes/prmCartesianImpedance.h"
#include "cisstParameterTypes/prmForwardKinematicsRequest.h"
#include "cisstParameterTypes/prmForwardKinematicsResponse.h"
#include "cisstParameterTypes/prmInverseKinematicsRequest.h"
#include "cisstParameterTypes/prmInverseKinematicsResponse.h"

#include <cisstParameterTypes/prmRobotState.h>

#include <cisstParameterTypes/prmStateJoint.h>
#include <cisstParameterTypes/prmConfigurationJoint.h>
#include <cisstParameterTypes/prmOperatingState.h>
#include <cisstParameterTypes/prmActuatorState.h>

#include <cisstParameterTypes/prmStateCartesian.h>
#include <cisstParameterTypes/prmBaseFrame.h>
#include <cisstParameterTypes/prmServoCartesian.h>
#include <cisstParameterTypes/prmServoJoint.h>

#include <cisstParameterTypes/prmImageFrame.h>
#include <cisstParameterTypes/prmCameraInfo.h>
#include <cisstParameterTypes/prmDepthMap.h>
#include <cisstParameterTypes/prmKeyValue.h>

#include <cisstParameterTypes/prmSimulationType.h>

#endif // _prmPython_h
