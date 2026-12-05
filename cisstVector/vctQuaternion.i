// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-08-19
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include "cisstVector/vctQuaternionBase.h"

// instantiate the templated base class
%include "cisstVector/vctQuaternionBase.h"
%template(vctQuat) vctQuaternionBase<vctDynamicVector<double> >;

%{
    typedef vctQuaternionBase<vctDynamicVector<double> > vctQuat;
%}

typedef vctQuaternionBase<vctDynamicVector<double> > vctQuat;


%types(vctQuat *);

