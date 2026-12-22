// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-12-10
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include <cisstCommon/cmnPortability.h>
#include <cisstMultiTask/mtsTaskFromSignal.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsCommandVoid.h>
#include <cisstMultiTask/mtsManagerComponentBase.h>


mtsTaskFromSignal::mtsTaskFromSignal(const std::string & name,
                                     unsigned int sizeStateTable):
    mtsTaskContinuous(name, sizeStateTable)
{
    this->Init();
}


mtsTaskFromSignal::mtsTaskFromSignal(const mtsTaskConstructorArg & arg):
    mtsTaskContinuous(arg.Name, arg.StateTableSize)
{
    this->Init();
}


void mtsTaskFromSignal::Init(void)
{
    this->PostCommandQueuedCallable = mtsMakeCallableVoid(&mtsTaskFromSignal::PostCommandQueuedMethod,
                                                          this);
}


void mtsTaskFromSignal::PostCommandQueuedMethod(void) {
    Wakeup();
}


void * mtsTaskFromSignal::RunInternal(void * CMN_UNUSED(data)) {

    if (ExecIn && ExecIn->GetConnectedInterface()) {
        this->Logger()->error("RunInternal for {} called, even though task receives thread from {}",
                              this->GetName(), ExecIn->GetConnectedInterface()->GetComponent()->GetName());
        return 0;
    }

    this->Logger()->info("RunInternal: begin task {}", this->GetName());
    if (this->State == mtsComponentState::INITIALIZING) {
        this->StartupInternal();
    }

    // Use a local variable, currentState, because otherwise we can have a problem when this->State is
    // changed by another thread. Specifically, if the state is changed from READY to ACTIVE in between
    // these conditions, then both will evaluate to false.
    mtsComponentState currentState = this->State;
    while ((currentState == mtsComponentState::ACTIVE) || (currentState == mtsComponentState::READY)) {
        while (this->State == mtsComponentState::READY) {
            // Suspend the task until there is a call to Start().
            this->Logger()->info("RunInternal: wait to start task \"{}\"", this->GetName());
            WaitForWakeup();
        }
        if (this->State == mtsComponentState::ACTIVE) {
            DoRunInternal();
            // put the task to sleep until next signal
            WaitForWakeup();
        }
        currentState = this->State;
    }

    if (this->State == mtsComponentState::FINISHING) {
        this->Logger()->info("RunInternal: end of task \"{}\"", this->GetName());
        this->CleanupInternal();
    }
    void * returnValue = this->ReturnValue;
    return returnValue;
}


void mtsTaskFromSignal::Kill(void)
{
    this->Logger()->info("Kill: task \"{}\", current state \"{}\"", this->GetName(), this->State);
    mtsTask::Kill();
    // only difference is that we need to wake up the thread to make sure it processes the request
    Wakeup();
}


mtsInterfaceRequired * mtsTaskFromSignal::AddInterfaceRequiredWithoutSystemEventHandlers(const std::string & interfaceRequiredName,
                                                                                         mtsRequiredType required)
{
    // create a mailbox with post command queued command
    mtsMailBox * mailBox = new mtsMailBox(interfaceRequiredName + "Events",
                                          mtsInterfaceRequired::DEFAULT_MAIL_BOX_AND_ARGUMENT_QUEUES_SIZE,
                                          this->PostCommandQueuedCallable);
    mtsInterfaceRequired * result;
    if (mailBox) {
        // try to create and add interface
        result = this->AddInterfaceRequiredUsingMailbox(interfaceRequiredName, mailBox, required);
        if (!result) {
            delete mailBox;
        }
        return result;
    }
    this->Logger()->error("AddInterfaceRequired: unable to create mailbox for \"{}\"", interfaceRequiredName);
    delete mailBox;
    return 0;
}


mtsInterfaceProvided * mtsTaskFromSignal::AddInterfaceProvidedWithoutSystemEvents(const std::string & interfaceProvidedName,
                                                                                  mtsInterfaceQueueingPolicy queueingPolicy)
{
    mtsInterfaceProvided * interfaceProvided;
    if ((queueingPolicy == MTS_COMPONENT_POLICY)
        || (queueingPolicy == MTS_COMMANDS_SHOULD_BE_QUEUED)) {
        mtsCallableVoid postCommandQueuedCallable = this->PostCommandQueuedCallable;
        // If the internal provided interface (i.e., for the Manager Component Client), then the "post command queued"
        // callable object should be the one defined in mtsTask, which processes the mailbox if the task is not active.
        // Note that if the task is active, we always wait for the task's DoRunInternal method to process this mailbox.
        if (interfaceProvidedName == mtsManagerComponentBase::GetNameOfInterfaceInternalProvided())
            postCommandQueuedCallable = InterfaceProvidedToManagerCallable;
        interfaceProvided = new mtsInterfaceProvided(interfaceProvidedName, this, MTS_COMMANDS_SHOULD_BE_QUEUED, postCommandQueuedCallable);
    } else {
        this->Logger()->warn("AddInterfaceProvided: adding provided interface \"{}\" with policy MTS_COMMANDS_SHOULD_NOT_BE_QUEUED to task \"{}\". This bypasses built-in thread safety mechanisms, make sure your commands are thread safe. Furthermore, the thread will not wake up since the post queued command will not be executed.",
                             interfaceProvidedName, this->GetName());
        interfaceProvided = new mtsInterfaceProvided(interfaceProvidedName, this, MTS_COMMANDS_SHOULD_NOT_BE_QUEUED, 0);
    }
    if (interfaceProvided) {
        if (InterfacesProvided.AddItem(interfaceProvidedName, interfaceProvided)) {
            return interfaceProvided;
        }
        this->Logger()->error("AddInterfaceProvided: task \"{}\" unable to add interface \"{}\"",
                              this->GetName(), interfaceProvidedName);
        delete interfaceProvided;
        return 0;
    }
    this->Logger()->error("AddInterfaceProvided: task \"{}\" unable to create interface \"{}\"",
                          this->GetName(), interfaceProvidedName);
    return 0;
}
