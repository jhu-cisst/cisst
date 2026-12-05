// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-10-17
//
// Copyright (c) 2005-2007 Johns Hopkins University

/*!
  \file
  \brief Declaration of various constants
  \ingroup cisstCommon
*/
#pragma once

#ifndef _cmnConstants_h
#define _cmnConstants_h


#include <cisstCommon/cmnExport.h>


/*! PI */
const double cmnPI = 3.1415926535897932384626433832795029;

/*! PI / 2 */
const double cmnPI_2 = 1.5707963267948966192313216916397514;

/*! PI / 4 */
const double cmnPI_4 = 0.7853981633974483096156608458198757;

/*! PI / 180 : convert degrees to radians */
const double cmnPI_180 = cmnPI / 180.0;

/*! 180 / PI : convert radians to degrees */
const double cmn180_PI = 180.0 / cmnPI;


#endif // _cmnConstants_h

