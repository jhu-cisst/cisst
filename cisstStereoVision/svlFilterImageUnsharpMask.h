// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlFilterImageUnsharpMask_h
#define _svlFilterImageUnsharpMask_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageUnsharpMask : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageUnsharpMask();
    virtual ~svlFilterImageUnsharpMask();

    int SetAmount(int amount);
    int SetRadius(int radius);
    int SetThreshold(int threshold);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlSampleImage* OutputImage;

    int Amount;
    int Radius;
    int Threshold;

    void FilterBlur(unsigned char* img_in, unsigned char* img_out, const int width, const int height, int radius);
    void Sharpening(unsigned char* img_in, unsigned char* img_mask, unsigned char* img_out, const int width, const int height);
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageUnsharpMask)

#endif // _svlFilterImageUnsharpMask_h

