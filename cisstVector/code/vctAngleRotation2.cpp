// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-02-23
//
// Copyright (c) 2005-2018 Johns Hopkins University

#include <cisstVector/vctAngleRotation2.h>
#include <cisstVector/vctMatrixRotation2Base.h>


const vctAngleRotation2 &
vctAngleRotation2::Identity()
{
    static const vctAngleRotation2 result(0.0);
    return result;
}
