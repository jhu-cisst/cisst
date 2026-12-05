// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Copyright (c) 2010-2025 Johns Hopkins University

// ------------- Euler angle rotations -------------------

#ifndef _vctEulerRotation3_i
#define _vctEulerRotation3_i

%ignore Inverse;
%ignore Equal;
%ignore AlmostEqual;
%ignore Equivalent;
%ignore AlmostEquivalent;
%ignore operator==;

%include "cisstVector/vctEulerRotation3.h"

// Extend the class to add From(vctDynamicMatrix<double>), which due to the typemaps
// will accept numpy arrays.
%extend vctEulerRotation3 {
    ThisType & From(const vctDynamicMatrix<double> &matrixRot) throw(std::runtime_error) {
        vctMatRot3 temp;
        // Should be a better way to do this
        temp.From(matrixRot[0][0], matrixRot[0][1], matrixRot[0][2],
                  matrixRot[1][0], matrixRot[1][1], matrixRot[1][2],
                  matrixRot[2][0], matrixRot[2][1], matrixRot[2][2]);
        return $self->From(temp);
    }
    ThisType & FromNormalized(const vctDynamicMatrix<double> &matrixRot) {
        vctMatRot3 temp;
        // Should be a better way to do this
        temp.FromNormalized(matrixRot[0][0], matrixRot[0][1], matrixRot[0][2],
                            matrixRot[1][0], matrixRot[1][1], matrixRot[1][2],
                            matrixRot[2][0], matrixRot[2][1], matrixRot[2][2]);
        return $self->FromNormalized(temp);
    }
    ThisType & FromRaw(const vctDynamicMatrix<double> &matrixRot) {
        vctMatRot3 temp;
        // Should be a better way to do this
        temp.FromRaw(matrixRot[0][0], matrixRot[0][1], matrixRot[0][2],
                     matrixRot[1][0], matrixRot[1][1], matrixRot[1][2],
                     matrixRot[2][0], matrixRot[2][1], matrixRot[2][2]);
        return $self->FromRaw(temp);
    }
}

%template(vctEulerZYZRotation3) vctEulerRotation3<vctEulerRotation3Order::ZYZ >;
%template(vctEulerZYXRotation3) vctEulerRotation3<vctEulerRotation3Order::ZYX >;

#endif // _vctEulerRotation3_i
