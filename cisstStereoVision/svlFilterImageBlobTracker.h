// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _svlFilterImageBlobTracker_h
#define _svlFilterImageBlobTracker_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageBlobTracker : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageBlobTracker();
    virtual ~svlFilterImageBlobTracker();

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);

private:
    svlSampleBlobs *OutputBlobs;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageBlobTracker)

#endif // _svlFilterImageBlobTracker_h

