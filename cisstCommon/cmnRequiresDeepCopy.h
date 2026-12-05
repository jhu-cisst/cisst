// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-11-17
//
// Copyright (c) 2009-2021 Johns Hopkins University

/*!
  \file
  \brief Declaration of cmnRequiresDeepCopy
  \ingroup cisstCommon
*/
#pragma once

#ifndef _cmnRequiresDeepCopy_h
#define _cmnRequiresDeepCopy_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnThrow.h>

/*! Templated global function used to determine if a type/class
  requires deep copy or not. To be safe, the assumption is that all
  types require deep copy.  To avoid deep copies, the user must
  specialize this function for any new type. */
template <class _elementType>
bool cmnRequiresDeepCopy(void) {
    return true;
}

/*! Template specialization for native C/C++ types.  The assumption is
  that native types don't need deep copy. */
//@{
template <> inline bool cmnRequiresDeepCopy<float>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<double>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<long double>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<bool>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<char>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<unsigned char>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<short>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<unsigned short>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<int>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<unsigned int>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<long long int>(void) { return false; }
template <> inline bool cmnRequiresDeepCopy<unsigned long long int>(void) { return false; }
//@}

#include <string.h> // for memcpy
template <class _elementType>
void cmnMemcpy(_elementType * destination, const _elementType * source,
               const size_t size) {
    memcpy(reinterpret_cast<void *>(destination), reinterpret_cast<const void *>(source), size);
}

#include <string> // for template specialization
template <> inline void cmnMemcpy<std::string>(std::string *, const std::string *, size_t) {
    cmnThrow("cmnMemcpy should not be called with std::string");
}

#endif // _cmnRequiresDeepCopy_h
