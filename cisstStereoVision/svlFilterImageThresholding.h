// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _svlFilterImageThresholding_h
#define _svlFilterImageThresholding_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageThresholding : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageThresholding();

    void SetThreshold(unsigned int threshold);
    unsigned int GetThreshold() const;

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);

private:
    unsigned int Threshold;

    template<class _ValueType>
    void PerformThresholding(_ValueType* image, unsigned int pixelcount, const _ValueType threshold, const _ValueType max_value);
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageThresholding)

#endif // _svlFilterImageThresholding_h

