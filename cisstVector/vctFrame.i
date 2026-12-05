// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-01-10
//
// Copyright (c) 2010-2026 Johns Hopkins University

#ifndef _vctFrame_i
#define _vctFrame_i

#include "cisstVector/vctFrameBase.h"

%ignore Inverse;
%ignore ApplyTo;
%ignore ApplyInverseTo;
%ignore Equal;
%ignore AlmostEqual;
%ignore Equivalent;
%ignore AlmostEquivalent;
%ignore ProductOf;
%ignore operator==;

// Keep the non-const overloads (return mutable reference → numpy view sharing C++ memory).
// Ignore only the const overloads to avoid SWIG overload ambiguity.
%ignore vctFrameBase::Translation(void) const;
%ignore vctFrameBase::Rotation(void) const;

// instantiate the templated base class
%include "cisstVector/vctFrameBase.h"
%include "cisstVector/vctTransformationTypes.h"

// ------------- types used for vctFrm3 -------------------

// to get access to the translation data member
%include "cisstVector/vctDynamicVectorTypemaps.i"
%apply vctDynamicVector         {vctFixedSizeVector< vctMatrixRotation3< double,VCT_ROW_MAJOR >::value_type,vctFrameBase< vctMatrixRotation3< double,VCT_ROW_MAJOR > >::DIMENSION >};
%apply vctDynamicVector &       {vctFixedSizeVector< vctMatrixRotation3< double,VCT_ROW_MAJOR >::value_type,vctFrameBase< vctMatrixRotation3< double,VCT_ROW_MAJOR > >::DIMENSION > &};
%apply const vctDynamicVector & {const vctFixedSizeVector< vctMatrixRotation3< double,VCT_ROW_MAJOR >::value_type,vctFrameBase< vctMatrixRotation3< double,VCT_ROW_MAJOR > >::DIMENSION > &};

// to get access to the rotation data member
%include "cisstVector/vctDynamicMatrixTypemaps.i"
%apply vctDynamicMatrix         {vctFrameBase< vctMatrixRotation3< double,VCT_ROW_MAJOR > >::RotationType};
%apply vctDynamicMatrix &       {vctFrameBase< vctMatrixRotation3< double,VCT_ROW_MAJOR > >::RotationType &};
%apply const vctDynamicMatrix & {const vctFrameBase< vctMatrixRotation3< double,VCT_ROW_MAJOR > >::RotationType &};


%template(vctFrm3) vctFrameBase<vctRot3 >;

// type declarations for SWIG
%{
    typedef vctFrameBase<vctRot3> vctFrm3;
%}

typedef vctFrameBase<vctRot3 > vctFrm3;

%types(vctFrm3 *);


// ------------- types used for vctFrm4x4 -------------------
%apply vctDynamicMatrix         {vctFrame4x4<double>};
%apply vctDynamicMatrix &       {vctFrame4x4<double> &};
%apply const vctDynamicMatrix & {const vctFrame4x4<double> &};
%apply vctDynamicMatrix         {vctFrame4x4<double, VCT_ROW_MAJOR >};
%apply vctDynamicMatrix &       {vctFrame4x4<double, VCT_ROW_MAJOR > &};
%apply const vctDynamicMatrix & {const vctFrame4x4<double, VCT_ROW_MAJOR > &};

#endif // _vctFrame_i
