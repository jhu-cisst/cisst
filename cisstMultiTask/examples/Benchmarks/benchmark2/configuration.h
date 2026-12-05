// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2009-08-10
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _configuration_h
#define _configuration_h

#include <Eigen/Core>

#include <cisstCommon/cmnUnits.h>

const double confClientPeriod = 1.0 * cmn_ms;
const double confServerPeriod = 1.0 * cmn_ms;

const unsigned int confNumberOfSamples = 10000;
const unsigned int confNumberOfSamplesToSkip = 1000;

inline double StandardDeviation(const Eigen::VectorXd& vector) {
    double average = vector.sum() / vector.size();
    double normSquare = (vector.array() - average).matrix().squaredNorm();
    return sqrt(normSquare / vector.size());
}


#endif // _configuration_h
