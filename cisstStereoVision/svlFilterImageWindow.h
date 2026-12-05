// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2008
//
// Copyright (c) 2006-2019 Johns Hopkins University

#ifndef _svlFilterImageWindow_h
#define _svlFilterImageWindow_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>

// Forward declarations
class svlWindowManagerBase;
class svlWindowEventHandlerBase;
class svlWindowManagerThreadProc;
class osaThread;


class CISST_EXPORT svlFilterImageWindow : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

    friend class svlWindowManagerThreadProc;

public:
    svlFilterImageWindow();
    virtual ~svlFilterImageWindow();

    virtual int SetPosition(const int x, const int y, const unsigned int videoch = SVL_LEFT);
    virtual int GetPosition(int & x, int & y, unsigned int videoch = SVL_LEFT) const;
    virtual void SetEventHandler(svlWindowEventHandlerBase* handler);

    virtual void SetFullScreen(const bool & fullscreen);
    virtual void SetTitle(const std::string & title);
    virtual void GetIsVisible(bool & show) const {show = IsVisible;}
    virtual void GetFullScreen(bool & fullscreen) const;
    virtual void GetTitle(std::string & title) const;

    virtual void Show(unsigned int videoch = SVL_LEFT);
    virtual void Hide(unsigned int videoch = SVL_LEFT);

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    bool FullScreenFlag;
    bool PositionSetFlag;
    bool IsVisible;
    int PosX[2], PosY[2];
    std::string Title;
    osaThread* Thread;
    svlWindowManagerThreadProc* ThreadProc;
    bool StopThread;

    svlWindowManagerBase* WindowManager;
    svlWindowEventHandlerBase* EventHandler;

protected:
    virtual void CreateInterfaces();
    virtual void SetPositionLCommand(const vctInt2 & position);
    virtual void SetPositionRCommand(const vctInt2 & position);
    virtual void GetPositionLCommand(vctInt2 & position) const;
    virtual void GetPositionRCommand(vctInt2 & position) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageWindow)

#endif // _svlFilterImageWindow_h

