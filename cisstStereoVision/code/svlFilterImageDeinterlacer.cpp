// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

#include <cisstStereoVision/svlFilterImageDeinterlacer.h>


/******************************************/
/*** svlFilterImageDeinterlacer class *****/
/******************************************/

CMN_IMPLEMENT_SERVICES_DERIVED(svlFilterImageDeinterlacer, svlFilterBase)

svlFilterImageDeinterlacer::svlFilterImageDeinterlacer() :
    svlFilterBase()
{
    AddInput("input", true);
    AddInputType("input", svlTypeImageRGB);
    AddInputType("input", svlTypeImageRGBStereo);

    AddOutput("output", true);
    SetAutomaticOutputType(true);

    Algorithm.SetSize(SVL_MAX_CHANNELS);
    Algorithm.SetAll(svlImageProcessing::DI_Discarding);
}

int svlFilterImageDeinterlacer::Initialize(svlSample* syncInput, svlSample* &syncOutput)
{
    syncOutput = syncInput;
    return SVL_OK;
}

int svlFilterImageDeinterlacer::Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput)
{
    syncOutput = syncInput;
    _SkipIfAlreadyProcessed(syncInput, syncOutput);
    _SkipIfDisabled();

    svlSampleImage* img = dynamic_cast<svlSampleImage*>(syncInput);
    unsigned int videochannels = img->GetVideoChannels();
    unsigned int idx;

    _ParallelLoop(procInfo, idx, videochannels)
    {
        if (Algorithm[idx] != svlImageProcessing::DI_None) {
            svlImageProcessing::Deinterlace(img, idx, Algorithm[idx]);
        }
    }

    return SVL_OK;
}

void svlFilterImageDeinterlacer::SetAlgorithm(svlImageProcessing::DI_Algorithm algorithm, int videoch)
{
    if (videoch < 0) Algorithm.SetAll(algorithm);
    else if (videoch < static_cast<int>(SVL_MAX_CHANNELS)) Algorithm[videoch] = algorithm;
}

svlImageProcessing::DI_Algorithm svlFilterImageDeinterlacer::GetAlgorithm(unsigned int videoch)
{
    if (videoch < SVL_MAX_CHANNELS) return Algorithm[videoch];
    return svlImageProcessing::DI_None;
}


