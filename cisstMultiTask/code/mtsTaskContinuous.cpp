// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2008-09-23
//
// Copyright (c) 2008-2026 Johns Hopkins University

#include <cisstMultiTask/mtsTaskContinuous.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstCommon/cmnUnits.h>
#include <thread>


void * mtsTaskContinuous::RunInternal(void *data)
{
    if (ExecIn && ExecIn->GetConnectedInterface()) {
        this->Logger()->error("RunInternal for {} called, even though task receives thread from {}",
                              this->GetName(), ExecIn->GetConnectedInterface()->GetComponent()->GetName());
        return 0;
    }

    if (this->State == mtsComponentState::INITIALIZING) {
        SaveThreadStartData(data);
        this->StartupInternal();
        if (CaptureThread)
            return 0;
    }

    mtsComponentState currentState = this->State;
    while ((currentState == mtsComponentState::ACTIVE) || (currentState == mtsComponentState::READY)) {
        while (this->State == mtsComponentState::READY) {
            this->Logger()->info("RunInternal: {} wait to start.", this->GetName());
            WaitForWakeup();
        }
        if (this->State == mtsComponentState::ACTIVE)
            DoRunInternal();
        currentState = this->State;
    }

    this->Logger()->info("RunInternal: ending task {}", this->GetName());
    CleanupInternal();
    return this->ReturnValue;
}

void mtsTaskContinuous::StartInternal(void)
{
    Wakeup();
}

/********************* Task constructor and destructor *****************/

mtsTaskContinuous::mtsTaskContinuous(const std::string & name,
                                     unsigned int sizeStateTable,
                                     bool newThread):
    mtsTask(name, sizeStateTable),
    NewThread(newThread),
    CaptureThread(false)
{
}

mtsTaskContinuous::mtsTaskContinuous(const mtsTaskContinuousConstructorArg &arg) :
    mtsTask(arg.Name, arg.StateTableSize),
    NewThread(arg.NewThread),
    CaptureThread(false)
{
}

mtsTaskContinuous::~mtsTaskContinuous() {
    this->Logger()->info("Deleting task {}, current state = {}", this->GetName(), this->State);

    if (!this->IsTerminated()) {
        Kill();
        WaitToTerminate(1.0 * cmn_s);   // Wait 1 second for it to terminate
        this->Logger()->warn("mtsTaskContinuous destructor: thread failed to terminate after 1 second: {}", this->GetName());
    }
}


/********************* Methods to change task state ******************/

void mtsTaskContinuous::Create(void *data)
{
    if (this->State != mtsComponentState::CONSTRUCTED) {
        this->Logger()->info("Create: task {} cannot be created, state = {}", this->GetName(), this->State);
        return;
    }
    if (ExecIn && ExecIn->GetConnectedInterface()) {
        this->Logger()->info("Create: getting thread from component {}",
                             ExecIn->GetConnectedInterface()->GetComponent()->GetName());
        ChangeState(mtsComponentState::INITIALIZING);
        const mtsTask *srcTask = dynamic_cast<const mtsTask *>(ExecIn->GetConnectedInterface()->GetComponent());
        if (srcTask && srcTask->CheckForOwnThread()) {
            this->Logger()->info("Create: special case initialization from {}", srcTask->GetName());
            ThreadId = std::this_thread::get_id();
            StartupInternal();
        }
    }
    else {
        if (ExecIn) {
            if (!RemoveInterfaceRequired(ExecIn->GetName())) {
                this->Logger()->warn("Create: failed to remove ExecIn required interface");
            }
            ExecIn = 0;
        }
        if (NewThread) {
            this->Logger()->info("Create: creating thread for task {}", this->GetName());
            ChangeState(mtsComponentState::INITIALIZING);
            Thread = std::thread([this, data]() { RunInternal(data); });
            ThreadId = Thread.get_id();
        }
        else {
            this->Logger()->info("Create: using current thread for task {}", this->GetName());
            ThreadId = std::this_thread::get_id();
            CaptureThread = true;
            ChangeState(mtsComponentState::INITIALIZING);
            RunInternal(data);
        }
    }
}


void mtsTaskContinuous::Start(void)
{
    if (this->State == mtsComponentState::INITIALIZING) {
        WaitToStart(this->InitializationDelay);
    }

    if (this->State == mtsComponentState::READY) {
        this->Logger()->info("Start: starting task {}", this->GetName());
        ChangeState(mtsComponentState::ACTIVE);
        if (CaptureThread) {
            if (Thread.get_id() != std::this_thread::get_id()) {
                this->Logger()->error("Start: cannot start task {} (wrong thread)", this->GetName());
                return;
            }
            CaptureThread = false;
            this->Logger()->info("Start: started task {} with current thread", this->GetName());
            RunInternal(ThreadStartData);
        }
        StartInternal();
        this->Logger()->info("Start: started task {}", this->GetName());
    } else if (this->State == mtsComponentState::ACTIVE) {
        return;
    } else {
        this->Logger()->error("Start: could not start task {}, state = {}", this->GetName(), this->State);
    }
}

void mtsTaskContinuous::Suspend(void)
{
    if (this->State == mtsComponentState::ACTIVE) {
        this->Logger()->info("Suspend: suspending task {}", this->GetName());
        ChangeState(mtsComponentState::READY);
    }
}

void mtsTaskContinuous::Kill(void)
{
    mtsComponentState oldState = this->State;
    BaseType::Kill();
    // If task is suspended, we need to restart it so that it can respond to
    // the Kill request.
    if (oldState == mtsComponentState::READY) {
        StartInternal();
    }
}
