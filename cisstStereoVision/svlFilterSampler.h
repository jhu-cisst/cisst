// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _svlFilterSampler_h
#define _svlFilterSampler_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>

// Forward declarations
class svlBufferSample;


class CISST_EXPORT svlFilterSampler : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterSampler();

    const svlSample* PullSample(bool waitfornew, double timeout);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlBufferSample* Buffer;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterSampler)

#endif // _svlFilterSampler_h

