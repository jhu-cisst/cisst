// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi, Anton Deguet
// Created on: 2011
//
// Copyright (c) 2010-2011 Johns Hopkins University

#ifndef _svlFilterCapFramerate_h
#define _svlFilterCapFramerate_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterCapFramerate : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

    double DesiredFrameInterval;
    double TimeForLastFrame;

 public:
    svlFilterCapFramerate(void);
    double SetTimeInterval(double maxFrameIntervalInSeconds);

 protected:
    virtual int Initialize(svlSample * syncInput, svlSample * & syncOutput);
    virtual int Process(svlProcInfo * procInfo, svlSample * syncInput, svlSample * & syncOutput);
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterCapFramerate)

#endif // _svlFilterCapFramerate_h
