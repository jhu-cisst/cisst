// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-02-11
//
// Copyright (c) 2003-2026 Johns Hopkins University

#pragma once
#ifndef _vctRandomFixedSizeMatrix_h
#define _vctRandomFixedSizeMatrix_h

/*!
  \file
  \brief Definition of vctRandom for fixed size matrices.
*/

#include <cisstCommon/cmnRandomSequence.h>
#include <cisstCommon/cmnPortability.h>

#include <cisstVector/vctForwardDeclarations.h>
#include <cisstVector/vctFixedSizeMatrix.h>

/*!
  \ingroup cisstVector

  Define the global function vctRandom to initialize a fixed size
  matrix with random elements.  The function takes a range from which
  to choose random elements.

  \note The function uses the global instance of cmnRandomSequence to
  extract random values.  As we have a vague plan to allow for
  multiple random sequence objects to coexist, these interfaces may
  need to be changed.
*/
template <vct::size_type _rows, vct::size_type _cols,
          vct::stride_type _rowStride, vct::stride_type _colStride,
          class _elementType, class _dataPtrType>
void vctRandom(vctFixedSizeMatrixBase<_rows, _cols, _rowStride, _colStride,
               _elementType, _dataPtrType> & matrix,
               const _elementType min,
               const _elementType max) {
    cmnRandomSequence & randomSequence = cmnRandomSequence::GetInstance();
    typedef vctFixedSizeMatrixBase<_rows, _cols, _rowStride, _colStride, _elementType, _dataPtrType> MatrixType;
    const typename MatrixType::iterator end = matrix.end();
    typename MatrixType::iterator iter;
    for (iter = matrix.begin(); iter != end; ++iter) {
        randomSequence.ExtractRandomValue(min, max,
                                          *iter);
    }
}

template <class _elementType, vct::size_type _rows, vct::size_type _cols,
          vct::stride_type _rowStride, vct::stride_type _colStride>
void vctRandom(vctFixedSizeMatrixRef<_elementType, _rows, _cols, _rowStride, _colStride> && matrix,
               const _elementType min,
               const _elementType max) {
    typename vctFixedSizeMatrixRef<_elementType, _rows, _cols, _rowStride, _colStride>::BaseType & base = matrix;
    vctRandom(base, min, max);
}

#endif  // _vctRandomFixedSizeMatrix_h
