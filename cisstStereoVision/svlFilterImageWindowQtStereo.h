// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2019 Johns Hopkins University

#ifndef _svlFilterImageWindowQtStereo_h
#define _svlFilterImageWindowQtStereo_h

#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExportQt.h>

// Forward declarations
class svlWindowManagerQt4OpenGLStereo;
class svlWindowEventHandlerBase;
class svlWindowManagerThreadProc;
class osaThread;


class CISST_EXPORT svlFilterImageWindowQtStereo : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

    friend class svlWindowManagerThreadProc;

public:
    svlFilterImageWindowQtStereo();
    virtual ~svlFilterImageWindowQtStereo();

    virtual void SetPosition(const int x, const int y);
    virtual int GetPosition(int & x, int & y) const;
    virtual void SetEventHandler(svlWindowEventHandlerBase* handler);

    virtual void SetFullScreen(const bool & fullscreen);
    virtual void SetTitle(const std::string & title);
    virtual void GetFullScreen(bool & fullscreen) const;
    virtual void GetTitle(std::string & title) const;

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual int Release();

private:
    bool FullScreenFlag;
    bool PositionSetFlag;
    int PosX, PosY;
    std::string Title;
    osaThread* Thread;
    svlWindowManagerThreadProc* ThreadProc;
    bool StopThread;

    svlWindowManagerQt4OpenGLStereo* WindowManager;
    svlWindowEventHandlerBase* EventHandler;

protected:
    virtual void CreateInterfaces();
    virtual void SetPositionCommand(const vctInt2 & position);
    virtual void GetPositionCommand(vctInt2 & position) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageWindowQtStereo)

#endif // _svlFilterImageWindowQtStereo_h

