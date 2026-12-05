// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi, Simon DiMaio, Anton Deguet
// Created on: 2008-06-10
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisst3DUserInterface/ui3VideoInterfaceFilter.h>
#include <cisst3DUserInterface/ui3BehaviorBase.h>


ui3VideoInterfaceFilter::ui3VideoInterfaceFilter(svlStreamType streamtype, size_t streamid, ui3BehaviorBase* behavior) :
    svlFilterBase(),
    OutputImage(0),
    StreamID(streamid),
    ParentBehavior(behavior)
{
    CMN_ASSERT(behavior);

    AddInput("input", true);
    AddInputType("input", streamtype);
    AddOutput("output", true);
    SetAutomaticOutputType(true);
}

ui3VideoInterfaceFilter::~ui3VideoInterfaceFilter()
{
}

int ui3VideoInterfaceFilter::Initialize(svlSample* syncInput, svlSample* &syncOutput)
{
    syncOutput = syncInput;
    OutputImage = dynamic_cast<svlSampleImage*>(syncOutput);
    return SVL_OK;
}

int ui3VideoInterfaceFilter::Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput)
{
    syncOutput = syncInput;
    OutputImage = dynamic_cast<svlSampleImage*>(syncOutput);
    _SkipIfAlreadyProcessed(syncInput, syncOutput);

    // for now, ui3BehaviorBase::OnStreamSample remains single threaded for the
    // sake of simplicity but we can make it multithreaded later by simply
    // passing the procInfo to it
    _OnSingleThread(procInfo) {
        ParentBehavior->OnStreamSample(syncInput, StreamID);
    }
    return SVL_OK;
}

unsigned int ui3VideoInterfaceFilter::GetWidth(unsigned int videoch)
{
    if (!OutputImage) return 0;
    return OutputImage->GetWidth(videoch);
}

unsigned int ui3VideoInterfaceFilter::GetHeight(unsigned int videoch)
{
    if (!OutputImage) return 0;
    return OutputImage->GetHeight(videoch);
}

