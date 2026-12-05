// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterStereoImageSplitter_h
#define _svlFilterStereoImageSplitter_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterStereoImageSplitter : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterStereoImageSplitter();
    virtual ~svlFilterStereoImageSplitter();

    int SetLayout(svlStereoLayout layout);
    svlStereoLayout GetLayout();

protected:
    virtual int OnConnectInput(svlFilterInput &input, svlStreamType type);
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlSampleImage* OutputImage;

    svlStereoLayout Layout;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterStereoImageSplitter)

#endif // _svlFilterStereoImageSplitter_h

