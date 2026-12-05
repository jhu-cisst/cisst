// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterImageZoom_h
#define _svlFilterImageZoom_h

#include <cisstStereoVision/svlFilterImageCenterFinder.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageZoom : public svlFilterBase, public svlFilterImageCenterFinderInterface
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageZoom();
    virtual ~svlFilterImageZoom();

    int SetZoom(double zoom, unsigned int videoch = SVL_LEFT);
    double GetZoom(unsigned int videoch = SVL_LEFT);
    int SetCenter(int x, int y, unsigned int videoch = SVL_LEFT);
    int GetCenter(int & x, int & y, unsigned int videoch = SVL_LEFT);
    void SetInterpolation(bool enable);

    // Inherited from svlFilterImageCenterFinderInterface
    virtual int OnChangeCenter(int x, int y, unsigned int videoch = SVL_LEFT);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlSampleImage* OutputImage;

    bool InterpolationEnabled;
    vctFixedSizeVector<svlPoint2D, SVL_MAX_CHANNELS> Center;
    vctFixedSizeVector<double, SVL_MAX_CHANNELS> Zoom;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageZoom)

#endif // _svlFilterImageZoom_h

