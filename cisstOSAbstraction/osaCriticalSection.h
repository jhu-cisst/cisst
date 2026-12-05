// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi, Min Yang Jung
// Created on: 2008
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _osaCriticalSection_h
#define _osaCriticalSection_h


#include <cisstCommon/cmnPortability.h>

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
#include <cisstOSAbstraction/osaMutex.h>
#endif


// Always include last
#include <cisstOSAbstraction/osaExport.h>

class CISST_EXPORT osaCriticalSection
{
    friend class osaMutexTest;

#if (CISST_OS == CISST_WINDOWS)
    // for Windows only, hide critical section handle in internals
    enum {INTERNALS_SIZE = 64};
    char Internals[INTERNALS_SIZE];
#endif
#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_SOLARIS) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
    enum {INTERNALS_SIZE = 0};
    osaMutex Mutex;
#endif

    /*! Return the size of the actual object used by the OS.  This is
      used for testing only. */
    static unsigned int SizeOfInternals(void);

 public:
    osaCriticalSection();
    ~osaCriticalSection();

    bool TryEnter(void);
    void Enter(void);
    void Leave(void);
};

#endif // _osaCriticalSection_h
