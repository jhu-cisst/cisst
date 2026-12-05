// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _svlFilterImageBorder_h
#define _svlFilterImageBorder_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageBorder : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageBorder();

    int SetBorders(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int videoch = SVL_LEFT);
    int GetBorders(unsigned int& left, unsigned int& top, unsigned int& right, unsigned int& bottom, unsigned int videoch = SVL_LEFT);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    svlSampleImage* OutputImage;

    vctDynamicVector<vctUInt4> Borders;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageBorder)

#endif // _svlFilterImageBorder_h

