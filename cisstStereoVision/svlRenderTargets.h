// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009-03-12
//
// Copyright (c) 2006-2009 Johns Hopkins University

#ifndef _svlRenderTargets_h
#define _svlRenderTargets_h

#include <cisstStereoVision/svlStreamManager.h>
#include <cisstVector/vctDynamicVector.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class svlRenderTargets;

class CISST_EXPORT svlRenderTargetBase
{
friend class svlRenderTargets;

protected:
    svlRenderTargetBase() {}
    virtual ~svlRenderTargetBase() {}

public:
    virtual bool SetImage(unsigned char* buffer, int offsetx, int offsety, bool vflip) = 0;
    virtual unsigned int GetWidth() = 0;
    virtual unsigned int GetHeight() = 0;
};


class CISST_EXPORT svlRenderTargets
{
private:
    svlRenderTargets();
    ~svlRenderTargets();

public:
    static svlRenderTargets* Instance();
    static svlRenderTargetBase* Get(unsigned int deviceID);
    static void Release(unsigned int deviceID);
    static void ReleaseAll();

private:
    vctDynamicVector<int> TargetDeviceID;
    vctDynamicVector<svlRenderTargetBase*> Targets;
};


#endif // _svlRenderTargets_h

