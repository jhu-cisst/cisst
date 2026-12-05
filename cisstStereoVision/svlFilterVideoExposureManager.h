// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterVideoExposureManager_h
#define _svlFilterVideoExposureManager_h

#include <cisstStereoVision/svlFilterBase.h>
#include <cisstStereoVision/svlFilterSourceVideoCapture.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterVideoExposureManager : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterVideoExposureManager();

    virtual int SetVideoCaptureFilter(svlFilterSourceVideoCapture* sourcefilter);
    virtual svlFilterSourceVideoCapture* GetVideoCaptureFilter() const;
    virtual void SetSaturationTolerance(double tolerance);
    virtual double GetSaturationTolerance() const;
    virtual void SetSaturationThreshold(unsigned char threshold);
    virtual unsigned char GetSaturationThreshold() const;
    virtual void SetMaxGain(unsigned int maxgain);
    virtual unsigned int GetMaxGain() const;
    virtual void SetMaxShutter(unsigned int maxshutter);
    virtual unsigned int GetMaxShutter() const;

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);

protected:
    svlFilterSourceVideoCapture* SourceFilter;
    double Tolerance;
    unsigned char Threshold;
    int MaxGain;
    int MaxShutter;

    vctDynamicVector<unsigned int> Histogram;

    virtual void GetSaturationRatio(svlSampleImage* image, const unsigned int videoch, double& saturation, unsigned int& maxval);
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterVideoExposureManager)

#endif // _svlFilterVideoExposureManager_h

