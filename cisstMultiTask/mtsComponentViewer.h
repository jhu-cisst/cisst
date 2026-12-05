// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2010-09-07
//
// Copyright (c) 2010-2026 Johns Hopkins University

/*!
  \file
  \brief Definition of the task viewer
  \ingroup cisstMultiTask
*/

#ifndef _mtsComponentViewer_h
#define _mtsComponentViewer_h


#include <cisstMultiTask/mtsTaskFromSignal.h>
#include <cisstMultiTask/mtsParameterTypes.h>
#include <cisstMultiTask/mtsManagerComponentBase.h>
#include <cisstMultiTask/mtsManagerComponentServices.h>
#include <cisstOSAbstraction/osaPipeExec.h>
#include <cisstOSAbstraction/osaThread.h>

// Always include last!
#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsComponentViewer : public mtsTaskFromSignal
{
   CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

private:

    // Utility method that sends the whole string except the '\0'
    void WriteString(osaPipeExec & pipe, const std::string & s, double timeoutInSec = 0.1);

protected:

    osaPipeExec UDrawPipe;
    bool UDrawPipeConnected;
    std::string UDrawResponse;

    bool ConnectionStarted;
    mtsDescriptionConnection ConnectionRequest;

    // Use a separate reader thread because osaPipeExec::Read is blocking.
    // This could be eliminated if a non-blocking Read is implemented.
    osaThread ReaderThread;
    osaThreadSignal ReadyToRead;
    void *ReadFromUDrawGraph(int);
    bool ReaderThreadFinished;
    bool WaitingForResponse;
    static void ParseArgs(const std::string &input, std::string &arg1, std::string &arg2);
    static bool ParseProcessAndComponent(const std::string &input, std::string &processName,
                                         std::string &componentName);
    virtual void ProcessResponse(void);

    bool ConnectToUDrawGraph(void);

    virtual void SendAllInfo(void);
    void ActivateMenuItems(void);

    std::string GetComponentInUDrawGraphFormat(const std::string & processName, const std::string & componentName,
                                               const mtsComponentState & componentState) const;
    std::string GetStateInUDrawGraphFormat(const mtsComponentState &componentState) const;
    std::string GetConnectionInUDrawGraphFormat(const mtsDescriptionConnection &connection) const;

    enum BorderType { BORDER_NONE, BORDER_SINGLE, BORDER_DOUBLE };
    void ChangeComponentBorder(const std::string &processName, const std::string &componentName, BorderType border);

    // Event Handlers
    virtual void AddComponentHandler(const mtsDescriptionComponent &componentInfo);
    virtual void RemoveComponentHandler(const mtsDescriptionComponent &componentInfo);
    virtual void ChangeStateHandler(const mtsComponentStateChange &componentStateChange);
    virtual void AddConnectionHandler(const mtsDescriptionConnection &connectionInfo);
    virtual void RemoveConnectionHandler(const mtsDescriptionConnection &connectionInfo);

public:

    mtsComponentViewer(const std::string & name);

    virtual ~mtsComponentViewer();
    void Configure(const std::string & CMN_UNUSED(filename)) override {}
    void Startup(void) override;
    void Run(void) override;
    void Cleanup(void) override;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsComponentViewer)

#endif // _mts_ComponentViewer.h
