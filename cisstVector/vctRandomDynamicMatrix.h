// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-02-11
//
// Copyright (c) 2003-2026 Johns Hopkins University

#pragma once
#ifndef _vctRandomDynamicMatrix_h
#define _vctRandomDynamicMatrix_h

/*!
  \file
  \brief Definition of vctRandom for dynamic matrices.
*/

#include <cisstCommon/cmnRandomSequence.h>
#include <cisstCommon/cmnPortability.h>

#include <cisstVector/vctForwardDeclarations.h>
#include <cisstVector/vctDynamicMatrix.h>

/*!
  \ingroup cisstVector

  Define the global function vctRandom to initialize a dynamic
  matrix with random elements.  The function takes a range from which
  to choose random elements.

  \note The function uses the global instance of cmnRandomSequence to
  extract random values.  As we have a vague plan to allow for
  multiple random sequence objects to coexist, these interfaces may
  need to be changed.
*/
template <class _matrixOwnerType, typename _elementType>
void vctRandom(vctDynamicMatrixBase<_matrixOwnerType, _elementType> & matrix,
               const typename vctDynamicMatrixBase<_matrixOwnerType, _elementType>::value_type min,
               const typename vctDynamicMatrixBase<_matrixOwnerType, _elementType>::value_type max)
{
    cmnRandomSequence & randomSequence = cmnRandomSequence::GetInstance();
    typedef vctDynamicMatrixBase<_matrixOwnerType, _elementType> MatrixType;
    const typename MatrixType::iterator end = matrix.end();
    typename MatrixType::iterator iter;
    for (iter = matrix.begin(); iter != end; ++iter) {
        randomSequence.ExtractRandomValue(min, max,
                                          *iter);
    }
}

template <typename _elementType>
void vctRandom(vctDynamicMatrixRef<_elementType> && matrix,
               const typename vctDynamicMatrixRef<_elementType>::value_type min,
               const typename vctDynamicMatrixRef<_elementType>::value_type max)
{
    typename vctDynamicMatrixRef<_elementType>::BaseType & base = matrix;
    vctRandom(base, min, max);
}

#endif  // _vctRandomDynamicMatrix_h
