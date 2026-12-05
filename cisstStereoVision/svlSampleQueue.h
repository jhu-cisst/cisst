// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009
//
// Copyright (c) 2006-2008 Johns Hopkins University

#ifndef _svlSampleQueue_h
#define _svlSampleQueue_h

#include <cisstOSAbstraction/osaThreadSignal.h>
#include <cisstOSAbstraction/osaCriticalSection.h>
#include <cisstStereoVision/svlTypes.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlSampleQueue
{
public:
    svlSampleQueue(svlStreamType type, unsigned int size);
    ~svlSampleQueue();

    bool Push(const svlSample* sample);
    svlSample* Pull(double timeout = 5.0);

    svlStreamType GetType();
    unsigned int GetLength();
    unsigned int GetUsage();
    double GetUsageRatio();
    unsigned int GetDroppedSampleCount();
    svlSample* Peek();

private:
    svlStreamType Type;
    unsigned int Size;
    unsigned int DroppedSamples;
    std::list<svlSample*> UnusedItems;
    std::list<svlSample*> BufferedItems;
    svlSample* PullItem;

    osaCriticalSection CS;
    osaThreadSignal NewSampleEvent;
};

/*
class CISST_EXPORT svlSampleQueu2
{
public:
    svlSampleQueu2(svlStreamType type, int length);
    ~svlSampleQueu2();

    svlStreamType GetType();
    int GetLength();
    int GetUsage();
    double GetUsageRatio();
    int GetDroppedSampleCount();

    bool PreAllocate(const svlSample* sample);

    bool Push(const svlSample* sample);
    svlSample* Pull(double timeout = 5.0);
    svlSample* Peek();

private:
    svlSampleQueu2();

    svlStreamType Type;
    const int Length;
    int Tail;
    int Head;
    int BufferUsage;
    int DroppedSamples;
    svlSample* ReadBuffer;
    vctDynamicVector<svlSample*> Buffer;
    osaCriticalSection CS;
    osaThreadSignal NewSampleEvent;
};
*/

#endif // _svlSampleQueue_h

