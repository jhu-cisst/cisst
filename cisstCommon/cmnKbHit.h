// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-12-22
//
// Copyright (c) 2013 Johns Hopkins University

#pragma once

#ifndef _cmnKbHit_h
#define _cmnKbHit_h

#include <cisstCommon/cmnPortability.h>

// Always the last cisst include
#include <cisstCommon/cmnExport.h>

/*! Non blocking wait for a key press.  This can be used in a loop
  allowing the user to press a key at anytime using something like
  `while (!cmnKbHit())`.  The key that was pressed can be retrieved
  using cmnGetChar().
*/
int CISST_EXPORT cmnKbHit(void);

#endif // _cmnKbHit_h

