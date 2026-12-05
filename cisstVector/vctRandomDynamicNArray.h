// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-02-11
//
// Copyright (c) 2007-2026 Johns Hopkins University

#pragma once
#ifndef _vctRandomDynamicNArray_h
#define _vctRandomDynamicNArray_h

/*!
  \file
  \brief Definition of vctRandom for dynamic nArrays.
*/

#include <cisstCommon/cmnRandomSequence.h>
#include <cisstCommon/cmnPortability.h>

#include <cisstVector/vctForwardDeclarations.h>
#include <cisstVector/vctDynamicNArray.h>

/*!
  \ingroup cisstVector

  Define the global function vctRandom to initialize a dynamic
  nArray with random elements.  The function takes a range from which
  to choose random elements.

  \note The function uses the global instance of cmnRandomSequence to
  extract random values.  As we have a vague plan to allow for
  multiple random sequence objects to coexist, these interfaces may
  need to be changed.
*/

template <class _nArrayOwnerType, typename _elementType, vct::size_type _dimension>
void vctRandom(vctDynamicNArrayBase<_nArrayOwnerType, _elementType, _dimension> & nArray,
               const typename vctDynamicNArrayBase<_nArrayOwnerType, _elementType, _dimension>::value_type min,
               const typename vctDynamicNArrayBase<_nArrayOwnerType, _elementType, _dimension>::value_type max)
{
    cmnRandomSequence & randomSequence = cmnRandomSequence::GetInstance();
    typedef typename vctDynamicNArrayBase<_nArrayOwnerType, _elementType, _dimension>::iterator iterator;
    iterator iter;
    const iterator end = nArray.end();
    for (iter = nArray.begin(); iter != end; iter++) {
        randomSequence.ExtractRandomValue(min, max, *iter);
    }
}

template <typename _elementType, vct::size_type _dimension>
void vctRandom(vctDynamicNArrayRef<_elementType, _dimension> && nArray,
               const typename vctDynamicNArrayRef<_elementType, _dimension>::value_type min,
               const typename vctDynamicNArrayRef<_elementType, _dimension>::value_type max)
{
    typename vctDynamicNArrayRef<_elementType, _dimension>::BaseType & base = nArray;
    vctRandom(base, min, max);
}


#endif  // _vctRandomDynamicNArray_h
