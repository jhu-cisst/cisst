// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlProcInfo_h
#define _svlProcInfo_h

// Always include last!
#include <cisstStereoVision/svlExport.h>

// Forward declarations
class osaCriticalSection;
class svlSyncPoint;


struct CISST_EXPORT svlProcInfo
{
    unsigned int        count;
    unsigned int        ID;
    svlSyncPoint*       sync;
    osaCriticalSection* cs;
};

#endif // _svlProcInfo_h

