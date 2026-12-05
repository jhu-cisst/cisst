// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2009-08-10
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _configuration_h
#define _configuration_h

#include <cisstCommon/cmnUnits.h>
#include <cisstVector/vctDynamicVector.h>

const double confClientPeriod = 1.0 * cmn_ms;
const double confServerPeriod = 1.0 * cmn_ms;

const unsigned int confNumberOfSamples = 10000;
const unsigned int confNumberOfSamplesToSkip = 1000;

inline double StandardDeviation(vctDynamicConstVectorRef<double> vector) {
    vctDynamicVector<double> copy(vector);
    double average = copy.SumOfElements() / copy.size();
    copy.Subtract(average);
    double normSquare = copy.NormSquare();
    return sqrt(normSquare / copy.size());
}


#endif // _configuration_h
