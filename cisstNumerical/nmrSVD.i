// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-12-29
//
// Copyright (c) 2005-2007 Johns Hopkins University

%include "cisstNumerical/nmrSVD.h"

%template(nmrSVDDynamicData) nmrSVDDynamicData::nmrSVDDynamicData<vctDynamicMatrixOwner<double> >;
%template(nmrSVDDynamicData) nmrSVDDynamicData::nmrSVDDynamicData<vctDynamicMatrixRefOwner<double> >;

%template(nmrSVD) nmrSVD<vctDynamicMatrixOwner<double> >;
%template(nmrSVD) nmrSVD<vctDynamicMatrixRefOwner<double> >;

