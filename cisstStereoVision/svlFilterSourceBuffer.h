// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ali Uneri
// Created on: 2010-05-27
//
// Copyright (c) 2010 Johns Hopkins University

#ifndef _svlFilterSourceBuffer_h
#define _svlFilterSourceBuffer_h

#include <cisstStereoVision/svlFilterSourceBase.h>
#include <cisstStereoVision/svlBufferSample.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterSourceBuffer : public svlFilterSourceBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterSourceBuffer();
    virtual ~svlFilterSourceBuffer();

    int SetBuffer(svlBufferSample& buffer);
    void SetTimeout(const double timeout = 5.0);

protected:
    virtual int Initialize(svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* &syncOutput);

private:
    svlSample* OutputSample;
    svlBufferSample* Buffer;
    double Timeout;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterSourceBuffer)

#endif  // _svlFilterSourceBuffer_h

