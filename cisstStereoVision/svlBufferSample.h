// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlBufferSample_h
#define _svlBufferSample_h

#include <cisstOSAbstraction/osaThreadSignal.h>
#include <cisstOSAbstraction/osaCriticalSection.h>
#include <cisstStereoVision/svlTypes.h>

#if (CISST_OS == CISST_WINDOWS)
#include <windows.h>
#endif 

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlBufferSample
{
public:
    svlBufferSample(svlStreamType type);
    //creates a new buffer based on an existing sample prototype (including size)
    svlBufferSample(const svlSample &sample);
    ~svlBufferSample();

    svlStreamType GetType() const;

    int Push(const svlSample* sample);
    svlSample* GetPushBuffer();
    void Push();

    svlSample* Pull(bool waitfornew, double timeout = 5.0);

private:
    svlBufferSample();

#if (CISST_OS == CISST_WINDOWS)
    LONG Next, Latest, Locked;
#else
    unsigned int Next, Latest, Locked;
#endif
    osaThreadSignal NewSampleEvent;
    svlSample* Buffer[3];

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS)
    osaCriticalSection CS;
#endif
};

#endif // _svlBufferSample_h

