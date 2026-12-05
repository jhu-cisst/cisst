// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-07-12
//
// Copyright (c) 2010-2016 Johns Hopkins University

/*!
  \file
  \brief Header files from cisstNumerical required to compile the SWIG generated Python wrappers
 */
#pragma once

#ifndef _nmrPython_h
#define _ntmPython_h

#include <cisstCommon/cmnPython.h>
#include <cisstVector/vctPython.h>

#include <cisstNumerical/nmrNetlib.h>

#if CISST_HAS_CISSTNETLIB
#include <cisstNumerical/nmrSVD.h>
#include <cisstNumerical/nmrPInverse.h>
#include <cisstNumerical/nmrRegistrationRigid.h>

// Following is declared in cisstNumerical.i
std::pair<vctFrm3, double> nmrRegistrationRigid(const vctDynamicMatrix<double> &dataSet1, const vctDynamicMatrix<double> &dataSet2)
{
    if ((dataSet1.cols() != 3) || (dataSet2.cols() != 3))
        cmnThrow(std::runtime_error("nmrRegistrationRigid: column size must be 3"));
    if (dataSet1.rows() != dataSet2.rows())
        cmnThrow(std::runtime_error("nmrRegistrationRigid: number of data points (row sizes) must be equal"));
    const vct3 *ptr1 = reinterpret_cast<const vct3 *>(dataSet1.Pointer());
    vctDynamicConstVectorRef<vct3> d1(dataSet1.rows(), ptr1, 1);
    const vct3 *ptr2 = reinterpret_cast<const vct3 *>(dataSet2.Pointer());
    vctDynamicConstVectorRef<vct3> d2(dataSet2.rows(), ptr2, 1);
    vctFrm3 transform;
    double fre;
    if (!nmrRegistrationRigid(d1, d2, transform, &fre))
        cmnThrow(std::runtime_error("nmrRegistrationRigid: failed to compute registration"));
    return std::pair<vctFrm3, double>(transform, fre);
}

#endif
 
#endif // _nmrPython_h
