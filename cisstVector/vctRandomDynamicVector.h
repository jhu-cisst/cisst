// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-02-11
//
// Copyright (c) 2003-2026 Johns Hopkins University

#pragma once
#ifndef _vctRandomDynamicVector_h
#define _vctRandomDynamicVector_h

/*!
  \file
  \brief Definition of vctRandom for dynamic vectors.
*/

#include <cisstCommon/cmnRandomSequence.h>
#include <cisstCommon/cmnPortability.h>

#include <cisstVector/vctForwardDeclarations.h>
#include <cisstVector/vctDynamicVector.h>

/*!
  \ingroup cisstVector

  Define the global function vctRandom to initialize a dynamic
  vector with random elements.  The function takes a range from which
  to choose random elements.

  \note The function uses the global instance of cmnRandomSequence to
  extract random values.  As we have a vague plan to allow for
  multiple random sequence objects to coexist, these interfaces may
  need to be changed.
*/
template <class _vectorOwnerType, typename _elementType>
void vctRandom(vctDynamicVectorBase<_vectorOwnerType, _elementType> & vector,
               const typename vctDynamicVectorBase<_vectorOwnerType, _elementType>::value_type min,
               const typename vctDynamicVectorBase<_vectorOwnerType, _elementType>::value_type max)
{
    cmnRandomSequence & randomSequence = cmnRandomSequence::GetInstance();
    typedef vctDynamicVectorBase<_vectorOwnerType, _elementType> VectorType;
    const typename VectorType::iterator end = vector.end();
    typename VectorType::iterator iter;
    for (iter = vector.begin(); iter != end; ++iter) {
        randomSequence.ExtractRandomValue(min, max,
                                          *iter);
    }
}

template <typename _elementType>
void vctRandom(vctDynamicVectorRef<_elementType> && vector,
               const typename vctDynamicVectorRef<_elementType>::value_type min,
               const typename vctDynamicVectorRef<_elementType>::value_type max)
{
    typename vctDynamicVectorRef<_elementType>::BaseType & base = vector;
    vctRandom(base, min, max);
}

#endif  // _vctRandomDynamicVector_h
