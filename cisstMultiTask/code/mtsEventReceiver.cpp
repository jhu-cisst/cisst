// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2010-09-24
//
// Copyright (c) 2010-2019 Johns Hopkins University

#include <cisstMultiTask/mtsEventReceiver.h>
#include <cisstOSAbstraction/osaThreadSignal.h>

//************************************* mtsEventReceiverBase ***************************************************

mtsEventReceiverBase::mtsEventReceiverBase()
    : Name("UnknownEventReceiver"),
      Required(nullptr),
      EventSignal(new osaThreadSignal()),
      OwnEventSignal(true)
{}

mtsEventReceiverBase::~mtsEventReceiverBase()
{
    if (OwnEventSignal) {
        delete EventSignal;
    }
}

void mtsEventReceiverBase::SetRequired(const std::string & name, mtsInterfaceRequired * interfaceRequired)
{
    SetName(name);
    Required = interfaceRequired;
    if (Required && (Required->MailBox)) {
        SetThreadSignal(Required->GetThreadSignal());
    }
}

void mtsEventReceiverBase::SetThreadSignal(osaThreadSignal* signal)
{
    if (OwnEventSignal) {
        delete EventSignal;
    }

    EventSignal = signal;
    OwnEventSignal = false;
}

bool mtsEventReceiverBase::CheckRequired() const
{
    if (Required == nullptr) {
        cmnLog::Logger()->warn("mtsEventReceiverBase: required interface not initialized. Please add event receiver to required interface before calling SetHandler.");
    }
    return Required != nullptr;
}

void mtsEventReceiverBase::ClearWait()
{
    EventSignal->Clear();
}

bool mtsEventReceiverBase::Wait()
{
    return EventSignal->Wait();
}

bool mtsEventReceiverBase::WaitWithTimeout(double timeoutInSec)
{
    return EventSignal->Wait(timeoutInSec);
}

void mtsEventReceiverBase::Detach()
{
    // TODO PK: to be implemented
}

//************************************* mtsEventReceiverVoid ***************************************************

mtsEventReceiverVoid::mtsEventReceiverVoid() : mtsEventReceiverBase(), Command(nullptr), UserHandler(nullptr)
{}

mtsCommandVoid* mtsEventReceiverVoid::GetCommand(void)
{
    if (!Command) {
        Command = std::make_unique<mtsCommandVoid>(
            mtsMakeCallableVoid(&mtsEventReceiverVoid::EventHandler, this),
            Name
        );
    }

    return Command.get();
}

void mtsEventReceiverVoid::EventHandler(void)
{
    if (UserHandler) {
        UserHandler->Execute(MTS_NOT_BLOCKING);
    }

    EventSignal->Raise();
}

void mtsEventReceiverVoid::SetHandlerCommand(mtsCommandVoid * commandHandler)
{
    if (commandHandler != UserHandler) {
        if ((UserHandler != nullptr) && (commandHandler != nullptr)) {
            cmnLog::Logger()->warn("SetHandlerCommand: changing event handler for void event \"{}\"", GetName());
        }
        UserHandler = commandHandler;
    }
}

bool mtsEventReceiverVoid::RemoveHandler(void)
{
    return CheckRequired() ? (Required->RemoveEventHandlerVoid(this->GetName())) : false;
}

void mtsEventReceiverVoid::ToStream(std::ostream & outputStream) const
{
    outputStream << "mtsEventReceiverVoid for " << this->Name;
    if (UserHandler)
        outputStream << ", handler = " << UserHandler->GetName();
}

//************************************* mtsEventReceiverWrite ***************************************************

mtsEventReceiverWrite::mtsEventReceiverWrite() : mtsEventReceiverBase(), Command(nullptr), UserHandler(nullptr), ArgPtr(nullptr)
{}

mtsCommandWriteBase* mtsEventReceiverWrite::GetCommand()
{
    if (!Command) {
        Command = std::make_unique<mtsCommandWriteGeneric<mtsEventReceiverWrite>>(
            &mtsEventReceiverWrite::EventHandler,
            this,
            Name,
            nullptr
        );
    }

    return Command.get();
}

void mtsEventReceiverWrite::EventHandler(const mtsGenericObject &arg)
{
    // Copy from arg to *ArgPtr. In many cases (e.g., for VoidReturn and WriteReturn commands)
    // &arg == ArgPtr (point to same memory), but this is handled in cmnClassServices::Create.
    if (ArgPtr && !ArgPtr->Services()->Create(ArgPtr, arg)) {
        cmnLog::Logger()->error("mtsEventReceiverWrite: could not copy from {} to {}",
                                arg.Services()->GetName(), ArgPtr->Services()->GetName());
        ArgPtr = nullptr; // Set this to signal an error
    }
    if (UserHandler) {
        UserHandler->Execute(arg, MTS_NOT_BLOCKING);
    }

    EventSignal->Raise();
}

void mtsEventReceiverWrite::SetHandlerCommand(mtsCommandWriteBase *cmdHandler)
{
    if (cmdHandler != UserHandler) {
        if ((UserHandler != 0) && (cmdHandler != nullptr)) {
            cmnLog::Logger()->warn("SetHandlerCommand: changing event handler for write event {}", GetName());
        }
        UserHandler = cmdHandler;
    }
}


void mtsEventReceiverWrite::PrepareWait(mtsGenericObject & arg)
{
    mtsEventReceiverBase::ClearWait();
    ArgPtr = &arg;
}
// Here, a false return value could mean that the wait failed, or that the wait succeeded but the return object
// is invalid.
bool mtsEventReceiverWrite::Wait(mtsGenericObject& arg)
{
    ArgPtr = &arg;
    bool ret = mtsEventReceiverBase::Wait();
    if (ArgPtr == nullptr) ret = false;
    return ret;
}

// Here, a false return value could mean that the wait failed, or that the wait succeeded but the return object
// is invalid.
bool mtsEventReceiverWrite::WaitWithTimeout(mtsGenericObject& arg, double timeoutInSec)
{
    ArgPtr = &arg;
    bool ret = mtsEventReceiverBase::WaitWithTimeout(timeoutInSec);
    if (ArgPtr == nullptr) ret = false;
    return ret;
}

void mtsEventReceiverWrite::ClearWait()
{
    mtsEventReceiverBase::ClearWait();
    ArgPtr = nullptr;
}

bool mtsEventReceiverWrite::RemoveHandler(void)
{
    return CheckRequired() ? (Required->RemoveEventHandlerWrite(this->GetName())) : false;
}

void mtsEventReceiverWrite::ToStream(std::ostream & outputStream) const
{
    outputStream << "mtsEventReceiverWrite for " << this->Name;
    if (UserHandler)
        outputStream << ", handler = " << UserHandler->GetName();
}
