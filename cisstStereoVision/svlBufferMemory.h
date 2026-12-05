// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlBufferMemory_h
#define _svlBufferMemory_h

#include <cisstVector/vctDynamicMatrixTypes.h>
#include <cisstOSAbstraction/osaThreadSignal.h>
#include <cisstOSAbstraction/osaCriticalSection.h>

#if (CISST_OS == CISST_WINDOWS)
#include <windows.h>
#endif 

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlBufferMemory
{
public:
    svlBufferMemory(unsigned int max_size);

    unsigned int GetMaxSize();

    unsigned char* GetPushBuffer();
    void Push(unsigned int used);

    bool Push(unsigned char* buffer, unsigned int used);

    unsigned char* Pull(unsigned int& used, double timeout);

private:
    svlBufferMemory();

#if (CISST_OS == CISST_WINDOWS)
    LONG Next, Latest, Locked;
#else
    unsigned int Next, Latest, Locked;
#endif
    osaThreadSignal NewFrameEvent;
    vctDynamicMatrix<unsigned char> Buffer;
    vctDynamicVector<unsigned int>  Used;

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS)
    osaCriticalSection CS;
#endif
};

#endif // _svlBufferMemory_h

