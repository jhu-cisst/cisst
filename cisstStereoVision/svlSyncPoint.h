// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2008
//
// Copyright (c) 2006-2008 Johns Hopkins University

#ifndef _svlSyncPoint_h
#define _svlSyncPoint_h

#include <cisstOSAbstraction/osaThreadSignal.h>
#include <cisstOSAbstraction/osaCriticalSection.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlSyncPoint
{
public:
    svlSyncPoint();
    virtual ~svlSyncPoint();

    int Count(unsigned int count);
    unsigned int Count();
    int Sync(unsigned int _id);
    void ReleaseAll();

private:
    unsigned int ThreadCount;
    int LastChanged;
    unsigned int CheckedInCounter;
    osaThreadSignal* ReleaseEvent;
    osaCriticalSection CS;
};

#endif // _svlSyncPoint_h

