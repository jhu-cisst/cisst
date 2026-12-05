// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky
// Created on: 2005-02-17
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include <cisstOSAbstraction/osaStopwatch.h>

double osaStopwatch::GetTimeGranularity(void) const
{
    return this->TimeGranularity;
}
