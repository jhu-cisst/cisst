// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2007
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlStreamBranchSource_h
#define _svlStreamBranchSource_h

#include <cisstStereoVision/svlFilterSourceBase.h>
#include <cisstStereoVision/svlSampleQueue.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class svlStreamBranchSource : public svlFilterSourceBase
{
friend class svlStreamManager;
friend class svlFilterOutput;
friend class svlStreamProc;

private:
    svlStreamBranchSource(svlStreamType type, unsigned int buffersize);
    svlStreamBranchSource();
    ~svlStreamBranchSource();

    int Initialize(svlSample* &syncOutput);
    int Process(svlProcInfo* procInfo, svlSample* &syncOutput);

    static bool IsTypeSupported(svlStreamType type);
    void SetInput(svlSample* syncInput);
    void PushSample(const svlSample* syncInput);

    bool InputBlocked;
    svlSampleQueue SampleQueue;
    svlSample* OutputSample;

public:
    int GetBufferUsage();
    double GetBufferUsageRatio();
    unsigned int GetDroppedSampleCount();
    int BlockInput(bool block);
};

#endif // _svlStreamBranchSource_h

