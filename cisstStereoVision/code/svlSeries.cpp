// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2007
//
// Copyright (c) 2006-2007 Johns Hopkins University

#include <cisstStereoVision/svlSeries.h>
#include <memory>


svlSeries::svlSeries()
{
    Order = 3;
    Filter = 0.0;
    FilterInv = 1.0 - Filter;
    T = 0;
    Dimension = Order + 1;
    PredictedValue = 0.0;
    Samples = 0;
    Series = 0;
}

svlSeries::~svlSeries()
{
    Release();
}

void svlSeries::Setup(unsigned int order, double filter)
{
    Release();

    Order = order;
    Filter = filter;
    FilterInv = 1.0 - Filter;
    T = 0;
    Dimension = Order + 1;
    PredictedValue = 0.0;

    Series = new double*[Dimension];
    for (unsigned int i = 0; i < Dimension; i ++) Series[i] = new double[Dimension];
    Samples = new double[Dimension];
}

void svlSeries::Release()
{
    if (Series) {
        for (unsigned int i = 0; i < Dimension; i ++) delete [] Series[i];
        delete [] Series;
        Series = 0;
    }
    if (Samples) {
        delete [] Samples;
        Samples = 0;
    }
}

void svlSeries::Push(double value)
{
    unsigned int i, j, factorial;
    double *dp;

    // initializing at the first sample
    if (T == 0) {
        Setup(Order, Filter);
        PredictedValue = value;
        for (i = 0; i < Dimension; i ++) Series[i][0] = value;
        for (j = 1; j < Dimension; j ++)
            for (i = 0; i < Dimension; i ++) Series[i][j] = 0.0;
    }

    // shift series
    dp = Series[Order];
    for (i = Order; i > 0; i --) {
        Series[i] = Series[i - 1];
        Samples[i] = Samples[i - 1];
    }
    Series[0] = dp;

    // add new value
    Samples[0] = value;
    Series[0][0] = Filter * PredictedValue + FilterInv * value; // filtered value

    // compute derivates
    for (i = 1; i < Dimension; i ++) Series[0][i] = Series[0][i - 1] - Series[1][i - 1];

    // compute predicition using Taylor series
    factorial = 1;
    PredictedValue = Series[0][0];
    factorial = 1;
    for (i = 1; i < Dimension; i ++) {
        factorial *= i;
        PredictedValue += Series[0][i] / factorial;
    }

    T ++;
}

