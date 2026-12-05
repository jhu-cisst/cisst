// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlFilterSourceDummy_h
#define _svlFilterSourceDummy_h

#include <cisstStereoVision/svlFilterSourceBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterSourceDummy : public svlFilterSourceBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterSourceDummy();
    svlFilterSourceDummy(svlStreamType type);
    svlFilterSourceDummy(const svlSampleImage & image);
    virtual ~svlFilterSourceDummy();

    int SetType(svlStreamType type);
    int SetImage(const svlSampleImage & image);

    int SetDimensions(unsigned int width, unsigned int height);
    void EnableNoiseImage(bool noise);

    unsigned int GetWidth(unsigned int videoch = SVL_LEFT) const;
    unsigned int GetHeight(unsigned int videoch = SVL_LEFT) const;

protected:
    virtual int Initialize(svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* &syncOutput);

private:
    svlSample* StoredSample;
    svlSample* OutputSample;
    unsigned int Width;
    unsigned int Height;
    bool Noise;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterSourceDummy)

#endif // _svlFilterSourceDummy_h

