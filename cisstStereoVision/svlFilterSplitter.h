// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterSplitter_h
#define _svlFilterSplitter_h

#include <cisstStereoVision/svlFilterBase.h>
#include <cisstStereoVision/svlFilterSplitterTypes.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterSplitter : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    typedef svlFilterSplitterTypes::OutputInfo OutputInfo;

public:
    svlFilterSplitter();

    int AddOutput(const std::string &name, const unsigned int threadcount = 1, const unsigned int buffersize = 1);

protected:
    virtual int OnConnectInput(svlFilterInput &input, svlStreamType type);
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);

private:
    vctDynamicVector<svlFilterOutput*> AsyncOutputs;

protected:
    virtual void CreateInterfaces();
    virtual void AddOutputCommand(const OutputInfo & output);
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterSplitter);

#endif // _svlFilterSplitter_h

