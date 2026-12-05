// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterImageConvolution_h
#define _svlFilterImageConvolution_h

#include <cisstStereoVision/svlFilterBase.h>
#include <cisstStereoVision/svlImageProcessing.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageConvolution : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlFilterImageConvolution();

    void SetKernel(const vctDynamicMatrix<double> & kernel);
    void SetKernel(const vctDynamicVector<double> & kernel_horiz, const vctDynamicVector<double> & kernel_vert);
    void SetAbsoluteResults(bool absres);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);

private:
    svlSampleImage* OutputImage;
    vctDynamicMatrix<double> Kernel;
    vctDynamicVector<double> KernelHoriz;
    vctDynamicVector<double> KernelVert;
    bool KernelSeparable;
    bool AbsoluteResults;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageConvolution)

#endif // _svlFilterImageConvolution_h

