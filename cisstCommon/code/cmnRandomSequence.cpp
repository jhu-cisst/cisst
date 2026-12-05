// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky, Anton Deguet
// Created on: 2003-06-09
//
// Copyright (c) 2003-2013 Johns Hopkins University

#include <cisstCommon/cmnRandomSequence.h>

const cmnRandomSequence::SeedType cmnRandomSequence::DefaultSeed = 1;
const cmnRandomSequence::ElementaryRandomNumber cmnRandomSequence::LowerRandomBound = 0;
const cmnRandomSequence::ElementaryRandomNumber cmnRandomSequence::UpperRandomBound = RAND_MAX;

cmnRandomSequence cmnRandomSequence::RandomInstance;

void cmnRandomSequence::ExtractRandomPermutation(const size_t length, size_t * array)
{
    size_t i;
    for (i = 0; i < length; ++i) {
        array[i] = i;
    }

    size_t next;
    size_t tmp;
    for (i = 0; i < length; ++i) {
        next = ExtractRandomSizeT(i, length);
        tmp = array[i];
        array[i] = array[next];
        array[next] = tmp;
    }
}
