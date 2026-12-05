// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009
//
// Copyright (c) 2006-2007 Johns Hopkins University

#include <cisstStereoVision/svlFilterDisparityMapToSurface.h>
#include <cisstStereoVision/svlImageProcessing.h>
#include <cisstStereoVision/svlFilterOutput.h>

/********************************************/
/*** svlFilterDisparityMapToSurface class ***/
/********************************************/

CMN_IMPLEMENT_SERVICES_DERIVED(svlFilterDisparityMapToSurface, svlFilterBase)

svlFilterDisparityMapToSurface::svlFilterDisparityMapToSurface() :
    svlFilterBase()
{
    AddInput("input", true);
    AddInputType("input", svlTypeMatrixFloat);

    AddOutput("output", true);
    SetAutomaticOutputType(false);
    GetOutput()->SetType(svlTypeImage3DMap);
}

int svlFilterDisparityMapToSurface::Initialize(svlSample* syncInput, svlSample* &syncOutput)
{
    OutputSurface.SetSize(syncInput);

    svlSampleMatrixFloat* matrix = dynamic_cast<svlSampleMatrixFloat*>(syncInput);

    ROI.Normalize();
    ROI.Trim(0, matrix->GetCols() - 1, 0, matrix->GetRows() - 1);

    syncOutput = &OutputSurface;

    return SVL_OK;
}

int svlFilterDisparityMapToSurface::Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput)
{
    syncOutput = &OutputSurface;
    _SkipIfAlreadyProcessed(syncInput, syncOutput);

    _OnSingleThread(procInfo)
    {
        svlImageProcessing::DisparityMapToSurface(dynamic_cast<svlSampleMatrixFloat*>(syncInput),
                                                  &OutputSurface,
                                                  Geometry,
                                                  ROI);
    }

    return SVL_OK;
}

int svlFilterDisparityMapToSurface::SetCameraGeometry(const svlCameraGeometry & geometry)
{
    if (IsInitialized()) return SVL_FAIL;
    Geometry = geometry;
    return SVL_OK;
}

int svlFilterDisparityMapToSurface::SetROI(const svlRect & rect)
{
    if (IsInitialized()) return SVL_FAIL;
    ROI = rect;
    return SVL_OK;
}

int svlFilterDisparityMapToSurface::SetROI(int left, int top, int right, int bottom)
{
    return SetROI(svlRect(left, top, right, bottom));
}

