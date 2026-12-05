// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-10-25
//
// Copyright (c) 2005-2012 Johns Hopkins University

#include <cisstCommon/cmnConstants.h>
#include <cisstVector/vctRodriguezRotation3Base.h>
#include <cisstVector/vctQuaternionRotation3Base.h>
#include <cisstVector/vctMatrixRotation3Base.h>


template<>
const vctRodriguezRotation3Base<vctFixedSizeVector<double, 3> > &
vctRodriguezRotation3Base<vctFixedSizeVector<double, 3> >::Identity()
{
    static const ThisType result(0.0, 0.0, 0.0);
    return result;
}


template<>
const vctRodriguezRotation3Base<vctFixedSizeVector<float, 3> > &
vctRodriguezRotation3Base<vctFixedSizeVector<float, 3> >::Identity()
{
    static const ThisType result(0.0f, 0.0f, 0.0f);
    return result;
}


// Force the instantiation of the templated classes
template class vctRodriguezRotation3Base<vctFixedSizeVector<double, 3> >;
template class vctRodriguezRotation3Base<vctFixedSizeVector<float, 3> >;
