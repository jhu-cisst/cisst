// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-09-14
//
// Copyright (c) 2007-2018 Johns Hopkins University

#include <cisstVector/vctFrame4x4ConstBase.h>
#include <cisstVector/vctTransformationTypes.h>


/* Fixed size, row major */
template <>
const vctFrame4x4ConstBase<vctFixedSizeMatrix<double, 4, 4> >::FrameValueType &
vctFrame4x4ConstBase<vctFixedSizeMatrix<double, 4, 4> >::Identity(void)
{
    static const FrameValueType result(ThisType::Eye());
    return result;
}

template <>
const vctFrame4x4ConstBase<vctFixedSizeMatrix<float, 4, 4> >::FrameValueType &
vctFrame4x4ConstBase<vctFixedSizeMatrix<float, 4, 4> >::Identity(void)
{
    static const FrameValueType result(ThisType::Eye());
    return result;
}

/* Fixed size, col major */
template <>
const vctFrame4x4ConstBase<vctFixedSizeMatrix<double, 4, 4, VCT_COL_MAJOR> >::FrameValueType &
vctFrame4x4ConstBase<vctFixedSizeMatrix<double, 4, 4, VCT_COL_MAJOR> >::Identity(void)
{
    static const FrameValueType result(ThisType::Eye());
    return result;
}

template <>
const vctFrame4x4ConstBase<vctFixedSizeMatrix<float, 4, 4, VCT_COL_MAJOR> >::FrameValueType &
vctFrame4x4ConstBase<vctFixedSizeMatrix<float, 4, 4, VCT_COL_MAJOR> >::Identity(void)
{
    static const FrameValueType result(ThisType::Eye());
    return result;
}
