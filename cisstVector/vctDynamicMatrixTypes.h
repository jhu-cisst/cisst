// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2003-09-12
//
// Copyright (c) 2003-2014 Johns Hopkins University

#pragma once
#ifndef _vctDynamicMatrixTypes_h
#define _vctDynamicMatrixTypes_h

/*!
  \file
  \brief Typedef for dynamic matrices
*/

#include <cisstVector/vctDynamicMatrix.h>

#include <cisstVector/vctDataFunctionsDynamicMatrix.h>

//@{
/*! Define some types of dynamic matrices */
typedef vctDynamicMatrix<double> vctDoubleMat;
typedef vctDynamicMatrix<double> vctMat;
typedef vctDynamicMatrix<float> vctFloatMat;
typedef vctDynamicMatrix<int> vctIntMat;
//@}

#endif  // _vctDynamicMatrixTypes_h

