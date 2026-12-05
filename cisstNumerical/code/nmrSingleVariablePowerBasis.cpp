// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky
// Created on: 2003-08-20
//
// Copyright (c) 2003-2007 Johns Hopkins University

#include <cisstNumerical/nmrSingleVariablePowerBasis.h>

#ifdef CISST_COMPILER_IS_MSVC
#pragma warning(push)
#pragma warning(disable:4996)
#endif  // ifdef CISST_COMPILER_IS_MSVC

void nmrSingleVariablePowerBasis::SetVariable(VariableType variable)
{
    PowersContainerType::const_iterator formerPowerIterator =
        PowersContainer.begin();
    PowersContainerType::iterator currentPowerIterator =
        PowersContainer.begin() + 1;
    PowersContainerType::iterator endPowerIterator =
        PowersContainer.end();
    nmrPolynomialTermPowerIndex::PowerType power = 1;
    for (; currentPowerIterator != endPowerIterator; 
    ++currentPowerIterator, ++power) {
        *currentPowerIterator = (*formerPowerIterator) * (*formerPowerIterator);
        if ( (power % 2) != 0 ) {
            *currentPowerIterator *= variable;
            ++formerPowerIterator;
        }
    }
}

#ifdef CISST_COMPILER_IS_MSVC
#pragma warning(pop)
#endif  // ifdef CISST_COMPILER_IS_MSVC
