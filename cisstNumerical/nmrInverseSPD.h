// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Simon Leonard
// Created on: 2013-08-20
//
// Copyright (c) 2006-2013 Johns Hopkins University

/*!
  \file
  \brief Declaration of nmrInverseSPD
*/


#ifndef _nmrInverseSPD_h
#define _nmrInverseSPD_h

#include <cisstCommon/cmnThrow.h>
#include <cisstVector/vctFixedSizeMatrix.h>
#include <cisstVector/vctDynamicMatrix.h>
#include <cisstNumerical/nmrNetlib.h>


#include <cisstNumerical/nmrExport.h>

//! Computes the inverse of a symmetric positive definite matrix
/**
   This computes the inverse of a symmetric positive definite (SPD) matrix. The 
   \f$ N \times N \f$ matrix is assumed SPD and only the lower triangular is
   considered in the computation. The upper triangular is assumed to be 
   symmetric even though it might not be as it is not used to compute the 
   inverse.
   \param[in] A A \f$ N \times N \f$ column major symmetric positive definite 
                matrix.
   \param[out] A The matrix inverse
*/
void CISST_EXPORT nmrInverseSPD( vctDynamicMatrix<double>& A );

#endif
