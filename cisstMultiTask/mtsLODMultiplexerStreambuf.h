// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2011-08-04
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _mtsLODMultiplexerStreambuf_h
#define _mtsLODMultiplexerStreambuf_h

#include <cisstCommon/cmnLODMultiplexerStreambuf.h>
#include <cisstCommon/cmnCallbackStreambuf.h>
#include <cisstOSAbstraction/osaThread.h>
#include <cisstOSAbstraction/osaMutex.h>

#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_SOLARIS) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_WINDOWS)
#include <map>
#elif (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_XENOMAI)
#include <vector>
#endif

class mtsLODMultiplexerStreambuf : public cmnLODMultiplexerStreambuf<char>
{
public:
    typedef cmnLODMultiplexerStreambuf<char> BaseType;
    typedef std::char_traits<char> TraitType;
    typedef cmnCallbackStreambuf<char> PerThreadChannelType; // per thread
    typedef BaseType::int_type IntType;

protected:
    // MJ: Use std::vector instead of std::map on Mac and Xenomai
#if (CISST_OS == CISST_LINUX_RTAI) || (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_SOLARIS) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_WINDOWS)
    // Map (osaThread, PerThreadBufferType)
    typedef std::map<osaThreadId, PerThreadChannelType*, osaThreadId> PerThreadChannelMapType;
    typedef std::pair<PerThreadChannelMapType::iterator, bool> PerThreadChannelMapPairType;
    PerThreadChannelMapType PerThreadChannelMap;
#elif (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_XENOMAI)
    typedef struct {
        osaThreadId ThreadId;
        PerThreadChannelType * PerThreadChannel;
    } PerThreadChannelElementType;
    typedef std::vector<PerThreadChannelElementType> PerThreadChannelContainerType;
    PerThreadChannelContainerType PerThreadChannelContainer;
#endif

    /*! To access internal container thread-safely */
    osaMutex PerThreadChannelMapSync;

    // Override these methods for log dispatch based on caller's thread id
    std::streamsize xsputn(const char * s, std::streamsize n, cmnLogLevel level);
    std::streamsize xsputn(const char *s, std::streamsize n);

    IntType overflow(IntType c, cmnLogLevel level);
    IntType overflow(IntType c = mtsLODMultiplexerStreambuf::TraitType::eof());

    int sync(void);

    /*! Get (per-thread) log channel for a thread given. If thread id was not
        registered yet, create new one. */
    PerThreadChannelType * GetThreadChannel(const osaThreadId& threadId);

public:
   mtsLODMultiplexerStreambuf();
   ~mtsLODMultiplexerStreambuf();
};

#endif
