// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlFilterImageSampler_h
#define _svlFilterImageSampler_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


// Forward declarations
class svlFilterImageSampler;


class CISST_EXPORT svlImageSamplerCallbackBase
{
friend class svlFilterImageSampler;

public:
    svlImageSamplerCallbackBase() { FrameCounter = 0; }
    virtual ~svlImageSamplerCallbackBase() {}

    // Callback
    virtual void FrameCallback(svlSampleImage * image,
                               svlBMPFileHeader * fileheader1, svlDIBHeader * dibheader1,
                               svlBMPFileHeader * fileheader2, svlDIBHeader * dibheader2) = 0;

    inline unsigned int GetFrameCounter(void) { return FrameCounter; }
    inline void ResetCounter(void) { FrameCounter = 0; }

private:
    unsigned int FrameCounter;

    virtual void PostCallback() { FrameCounter ++; }
};

class CISST_EXPORT svlFilterImageSampler : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageSampler();
    virtual ~svlFilterImageSampler();

    void SetCallback(svlImageSamplerCallbackBase* callbackobj);
    void SetDistanceIntensityRatio(float ratio) { DistanceScaling = ratio; }
    float GetDistanceIntensityRatio() { return DistanceScaling; }

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlImageSamplerCallbackBase* CallbackObj;
    svlBMPFileHeader* FileHeader[2];
    svlDIBHeader* DIBHeader[2];
    svlSampleImage* ImageBuffer;
    float DistanceScaling;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageSampler)

#endif // _svlFilterImageSampler_h

