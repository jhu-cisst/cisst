// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-10-08
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include <cisstVector/vctFixedSizeVector.h>
#include <cisstVector/vctDynamicVector.h>
#include <cisstVector/vctQuaternionBase.h>

template<>
vctQuaternionBase<vctFixedSizeVector<double, 4> >::vctQuaternionBase()
{}

template<>
vctQuaternionBase<vctFixedSizeVector<float, 4> >::vctQuaternionBase()
{}

template<>
vctQuaternionBase<vctDynamicVector<double> >::vctQuaternionBase()
{
    SetSize(SIZE);
}

template<>
vctQuaternionBase<vctDynamicVector<float> >::vctQuaternionBase()
{
    SetSize(SIZE);
}

