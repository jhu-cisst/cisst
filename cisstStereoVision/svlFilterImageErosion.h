// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _svlFilterImageErosion_h
#define _svlFilterImageErosion_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageErosion : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageErosion();
    virtual ~svlFilterImageErosion();

    void SetIterations(unsigned int iterations);
    unsigned int GetIterations() const;

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlSampleImage* OutputImage;
    svlSampleImage* TempImage;
    unsigned int Iterations;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageErosion)

#endif // _svlFilterImageErosion_h

