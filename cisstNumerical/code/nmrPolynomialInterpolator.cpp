// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky
// Created on: 2003-07-09
//
// Copyright (c) 2003-2007 Johns Hopkins University

#include <cisstNumerical/nmrPolynomialInterpolator.h>
#include <vnl/algo/vnl_svd.h>

std::vector<nmrPolynomialInterpolator::CoefficientType>
nmrPolynomialInterpolator::FitCoefficients(
        const nmrDynAllocPolynomialContainer & polynomial,
        unsigned int numPoints, InterpolationPointType interpolationPoints[],
        const ValueType functionValues[])
{
    const nmrPolynomialBase::TermCounterType numTerms = polynomial.GetNumberOfTerms();
    assert( numPoints >= numTerms );
    const unsigned int numVariables = polynomial.GetNumVariables();

    InterpolationMatrixType equationMatrix;

    nmrMultiVariablePowerBasis::StandardPowerBasis 
        powerBasis(polynomial.GetNumVariables(), polynomial.GetMaxDegree());

    GenerateTermMatrixForPoints(polynomial, numPoints, interpolationPoints, equationMatrix);

    std::vector<CoefficientType> result(numTerms, CoefficientType(0));

    vnl_svd<CoefficientType> vnlSvd(equationMatrix);

    int rc = vnlSvd.rank();

    vnlSvd.solve(functionValues, &(result.front()));

    return result;
}

void nmrPolynomialInterpolator::GenerateTermMatrixForPoints(
    const nmrDynAllocPolynomialContainer & polynomial,
    unsigned int numPoints,
    InterpolationPointType interpolationPoints[],
    InterpolationMatrixType & result)
{
    nmrPolynomialBase::TermCounterType numTerms = polynomial.GetNumberOfTerms();
    result.set_size(numPoints, numTerms);

    nmrMultiVariablePowerBasis::StandardPowerBasis 
        powerBasis(polynomial.GetNumVariables() , polynomial.GetMaxDegree());

    nmrDynAllocPolynomialContainer::TermConstIteratorType termIterator;


    unsigned int pointIndex = 0;
    for (pointIndex = 0; pointIndex < numPoints; ++pointIndex)
    {
        powerBasis.SetVariables( interpolationPoints[pointIndex] );
        polynomial.EvaluateBasisVector( powerBasis, result[pointIndex] );
    }
}

