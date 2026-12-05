// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#include <cisstStereoVision/svlBufferMemory.h>


/*********************************/
/*** svlBufferMemory class *******/
/*********************************/

svlBufferMemory::svlBufferMemory()
{
}

svlBufferMemory::svlBufferMemory(unsigned int size) :
    Next(1),
    Latest(0),
    Locked(2)
{
    Buffer.SetSize(3, size);
    Used.SetSize(3);
    Used.SetAll(0);
}

unsigned int svlBufferMemory::GetMaxSize()
{
    return static_cast<unsigned int>(Buffer.cols());
}

unsigned char* svlBufferMemory::GetPushBuffer()
{
    return Buffer.Row(Next).Pointer();
}

void svlBufferMemory::Push(unsigned int used)
{
    CMN_ASSERT(used <= Buffer.cols());

    Used[Next] = used;

    // Atomic exchange of values
#if (CISST_OS == CISST_WINDOWS)
    Next = InterlockedExchange(&Latest, Next);
#endif

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS)
    CS.Enter();
        int ti = Next;
        Next = Latest;
        Latest = ti;
    CS.Leave();
#endif

    NewFrameEvent.Raise();
}

bool svlBufferMemory::Push(unsigned char* buffer, unsigned int used)
{
    if (buffer == 0 || used > Buffer.cols()) return false;

    bool ret = true;

    // Copy memory to buffer
    memcpy(Buffer.Row(Next).Pointer(), buffer, used);
    Used[Next] = used;

    // Atomic exchange of values
#if (CISST_OS == CISST_WINDOWS)
    Next = InterlockedExchange(&Latest, Next);
#endif

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS)
    CS.Enter();
        int ti = Next;
        Next = Latest;
        Latest = ti;
    CS.Leave();
#endif

    NewFrameEvent.Raise();

    return ret;
}

unsigned char* svlBufferMemory::Pull(unsigned int& used, double timeout)
{
    if (timeout <= 0.0) {
        used = Used(Latest);
        if (used) return Buffer.Row(Latest).Pointer();
        return 0;
    }

    if (!NewFrameEvent.Wait(timeout)) return 0;

    // Atomic exchange of values
#if (CISST_OS == CISST_WINDOWS)
    Locked = InterlockedExchange(&Latest, Locked);
#endif

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS)
    CS.Enter();
        int ti = Locked;
        Locked = Latest;
        Latest = ti;
    CS.Leave();
#endif

    used = Used(Locked);
    if (used) return Buffer.Row(Locked).Pointer();
    return 0;
}

