// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlStreamProc_h
#define _svlStreamProc_h

#include <cisstOSAbstraction/osaForwardDeclarations.h>
#include <cisstStereoVision/svlForwardDeclarations.h>
#include <cisstStereoVision/svlTypes.h>


class svlStreamProc
{
public:
    svlStreamProc(unsigned int threadcount, unsigned int threadid);

    void* Proc(svlStreamManager* baseref);

private:
    svlStreamProc();

    double GetAbsoluteTime(osaTimeServer* timeserver);

    unsigned int ThreadID;
    unsigned int ThreadCount;
};

#endif // _svlStreamProc_h

