// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlFilterStereoImageOptimizer_h
#define _svlFilterStereoImageOptimizer_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterStereoImageOptimizer : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterStereoImageOptimizer();
    virtual ~svlFilterStereoImageOptimizer();

    int SetDisparity(int disparity);
    int SetRegionOfInterest(const svlRect &roi);
    int SetRegionOfInterest(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);

    void RecomputeColorBalance(bool always = false);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    unsigned int Disparity_Target;
    unsigned int Disparity;
    svlRect ROI_Target;
    svlRect ROI[2];
    int ColBal_Red;
    int ColBal_Green;
    int ColBal_Blue;
    int RecomputeRatios;
    int R[2];
    int G[2];
    int B[2];
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterStereoImageOptimizer)

#endif // _svlFilterStereoImageOptimizer_h

