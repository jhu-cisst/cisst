// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Simon Leonard
// Created on: 2013-06-11
//
// Copyright (c) 2004-2007 Johns Hopkins University

#ifndef _nmrSavitzkyGolay_h
#define _nmrSavitzkyGolay_h

#include <cisstVector/vctDynamicVector.h>
#include <cisstNumerical/nmrExport.h>

//! Savitzky Golay filter design
/**
   Creates a Savitzky-Golay FIR filter. The filter is defined by the order K
   of a polynomial, which derivative D to be filtered and the support defined
   by the filter size determined by the number of samples NL left of a data 
   point and the number of samples NR right of the data point. For a causal 
   filter NR=0
*/

vctDynamicVector<double> CISST_EXPORT nmrSavitzkyGolay( int K, 
							int D, 
							int NL, 
							int NR );

#endif
