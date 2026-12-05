// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2003-09-12
//
// Copyright (c) 2003-2014 Johns Hopkins University

#pragma once
#ifndef _vctDynamicVectorTypes_h
#define _vctDynamicVectorTypes_h

/*!
  \file
  \brief Typedef for dynamic vectors
*/

#include <cisstVector/vctDynamicVector.h>
#include <cisstVector/vctDynamicConstVectorRef.h>
#include <cisstVector/vctDynamicVectorRef.h>

#include <cisstVector/vctDataFunctionsDynamicVector.h>

//@{
/*! Define some types of dynamic vectors */
typedef vctDynamicVector<double> vctDoubleVec;
typedef vctDynamicVector<double> vctVec;
typedef vctDynamicVector<float> vctFloatVec;
typedef vctDynamicVector<int> vctIntVec;
typedef vctDynamicVector<unsigned int> vctUIntVec;
typedef vctDynamicVector<char> vctCharVec;
typedef vctDynamicVector<unsigned char> vctUCharVec;
typedef vctDynamicVector<bool> vctBoolVec;
typedef vctDynamicVector<short> vctShortVec;
typedef vctDynamicVector<unsigned short> vctUShortVec;
typedef vctDynamicVector<long> vctLongVec;
typedef vctDynamicVector<unsigned long> vctULongVec;
//@}


#endif  // _vctDynamicVectorTypes_h

