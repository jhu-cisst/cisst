// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterBase_h
#define _svlFilterBase_h

#include <map>

#include <cisstStereoVision/svlForwardDeclarations.h>
#include <cisstStereoVision/svlTypes.h>
#include <cisstStereoVision/svlSyncPoint.h>

#include <cisstMultiTask/mtsComponent.h>
#include <cisstMultiTask/mtsStateTable.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterBase : public mtsComponent
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT)

    friend class svlFilterInput;
    friend class svlFilterOutput;
    friend class svlStreamManager;
    friend class svlStreamProc;

public:
    svlFilterBase(void);
    virtual ~svlFilterBase();

    bool IsInitialized(void) const;
    bool IsRunning(void) const;
    unsigned int GetFrameCounter(void) const;

    svlFilterInput  * GetInput(void) const;
    svlFilterOutput * GetOutput(void) const;
    svlFilterInput  * GetInput(const std::string &inputname) const;
    svlFilterOutput * GetOutput(const std::string &outputname) const;

    void SetEnable(const bool & enable);
    void GetEnable(bool & enable) const;
    void Enable();
    void Disable();
    bool IsEnabled() const;
    bool IsDisabled() const;

protected:
    unsigned int FrameCounter;
    mtsStateTable StateTable;

    svlFilterInput  * AddInput(const std::string & inputName, bool trunk = true);
    svlFilterOutput * AddOutput(const std::string & outputName, bool trunk = true);
    int AddInputType(const std::string &inputname, svlStreamType type);
    int SetOutputType(const std::string &outputname, svlStreamType type);
    void SetAutomaticOutputType(bool autotype);

    virtual int  OnConnectInput(svlFilterInput &input, svlStreamType type);
    virtual int  Initialize(svlSample* syncInput, svlSample* &syncOutput) = 0;
    virtual int  OnStart(unsigned int procCount);
    virtual int  Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput) = 0;
    virtual void OnStop(void);
    virtual int  Release(void);

    int  IsDataValid(svlStreamType type, svlSample* data);
    bool IsNewSample(svlSample* sample);

private:
    bool   Enabled;
    bool   EnabledInternal;
    bool   Initialized;
    bool   Running;
    bool   AutoType;
    double PrevInputTimestamp;
};

CMN_DECLARE_SERVICES_INSTANTIATION(svlFilterBase)

#endif // _svlFilterBase_h

