// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2007
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlSeries_h
#define _svlSeries_h

// Always include last!
#include <cisstStereoVision/svlExport.h>

class CISST_EXPORT svlSeries
{
public:
    svlSeries();
    ~svlSeries();

    void Setup(unsigned int order, double filter);
    void Reset() { T = 0; PredictedValue = 0.0; }
    void Push(double value);
    double Prediction() { return PredictedValue; }

private:
    unsigned int T;
    unsigned int Order;
    unsigned int Dimension;
    double PredictedValue;
    double Filter, FilterInv;
    double* Samples;
    double** Series;

    void Release();
};

#endif // _svlSeries_h

