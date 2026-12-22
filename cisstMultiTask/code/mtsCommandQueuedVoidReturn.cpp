// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2010-09-16
//
// Copyright (c) 2010-2016 Johns Hopkins University

#include <cisstMultiTask/mtsCommandQueuedVoidReturn.h>
#include <cisstMultiTask/mtsCommandWriteBase.h>
#include <cisstMultiTask/mtsMailBox.h>


template <class _Base>
mtsCommandQueuedVoidReturnBase<_Base>::mtsCommandQueuedVoidReturnBase(const CallableType & callable, const std::string & name,
                                                                      const mtsGenericObject * resultPrototype,
                                                                      mtsMailBox * mailBox, size_t size):
    BaseType(callable, name, resultPrototype),
    MailBox(mailBox),
    ArgumentQueueSize(size),
    ReturnsQueue(),
    FinishedEventQueue()
{
    mtsGenericObject *obj = 0;
    ReturnsQueue.SetSize(size, obj);
    mtsCommandWriteBase *cmd = 0;
    FinishedEventQueue.SetSize(size, cmd);
}


template <class _Base>
mtsCommandQueuedVoidReturnBase<_Base>::~mtsCommandQueuedVoidReturnBase()
{
    // Destructor should probably go through the queue and make sure to send a response to any waiting component
    if (!MailBox->IsEmpty()) {
        cmnLog::Logger()->warn("{} destructor: mailbox for {} is not empty",
                               this->GetClassName(), this->GetName());
    }
}


template <>
std::string mtsCommandQueuedVoidReturnBase<mtsCommandVoidReturn>::GetClassName(void) const
{
    return std::string("mtsCommandQueuedVoidReturn");
}

template <>
std::string mtsCommandQueuedVoidReturnBase<mtsCommandRead>::GetClassName(void) const
{
    return std::string("mtsCommandQueuedRead");
}

template <class _Base>
mtsCommandQueuedVoidReturnBase<_Base> * mtsCommandQueuedVoidReturnBase<_Base>::Clone(mtsMailBox * mailBox, size_t size) const
{
    return new ThisType(this->Callable, this->Name, this->GetResultPrototype(), mailBox, size);
}

template <class _Base>
mtsExecutionResult mtsCommandQueuedVoidReturnBase<_Base>::Execute(mtsGenericObject & result)
{
    return Execute(result, 0);
}

template <class _Base>
mtsExecutionResult mtsCommandQueuedVoidReturnBase<_Base>::Execute(mtsGenericObject & result,
                                                                  mtsCommandWriteBase * finishedEventHandler)
{
    // check if this command is enabled
    if (!this->IsEnabled()) {
        return mtsExecutionResult::COMMAND_DISABLED;
    }
    // check if there is a mailbox (i.e. if the command is associated to an interface)
    if (!MailBox) {
        cmnLog::Logger()->error("{}: Execute: no mailbox for \"{}\"",
                                GetClassName(), this->Name);
        return mtsExecutionResult::COMMAND_HAS_NO_MAILBOX;
    }
    // check if all queues have some space
    if (ReturnsQueue.IsFull() || FinishedEventQueue.IsFull() || MailBox->IsFull()) {
        cmnLog::Logger()->warn("{}: Execute: Queue full for \"{}\" [{}|{}|{}]",
                               GetClassName(), this->Name,
                               ReturnsQueue.IsFull(),
                               FinishedEventQueue.IsFull(),
                               MailBox->IsFull());
        return mtsExecutionResult::COMMAND_ARGUMENT_QUEUE_FULL;
    }
    // copy the result to the local storage.
    auto returns_reservation = ReturnsQueue.Reserve(&result);
    if (!returns_reservation) {
        cmnLog::Logger()->error("{}: Execute: ReturnsQueue.Reserve failed for \"{}\"",
                                GetClassName(), this->Name);
        cmnThrow(GetClassName()+": Execute: ReturnsQueue.Reserve failed");
        return mtsExecutionResult::UNDEFINED;
    }
    // copy the finished event handler to the local storage.
    auto finished_reservation = FinishedEventQueue.Reserve(finishedEventHandler);
    if (!finished_reservation) {
        cmnLog::Logger()->error("{}: Execute: FinishedEventQueue.Reserve failed for \"{}\"",
                                GetClassName(), this->Name);
        cmnThrow(GetClassName()+": Execute: FinishedEventQueue.Reserve failed");
        return mtsExecutionResult::UNDEFINED;
    }
    // finally try to queue to mailbox
    auto mailbox_reservation = MailBox->Reserve(this);
    if (!mailbox_reservation) {
        cmnLog::Logger()->error("{}: Execute: MailBox.Reserve failed for \"{}\"",
                                GetClassName(), this->Name);
        cmnThrow(GetClassName()+": Execute: MailBox.Reserve failed");
        return mtsExecutionResult::UNDEFINED;
    }

    returns_reservation.commit();
    finished_reservation.commit();
    mailbox_reservation.commit();
    return mtsExecutionResult::COMMAND_QUEUED;
}


template <class _Base>
std::string mtsCommandQueuedVoidReturnBase<_Base>::GetMailBoxName(void) const
{
    return this->MailBox ? this->MailBox->GetName() : "null pointer!";
}


template <class _Base>
void mtsCommandQueuedVoidReturnBase<_Base>::ToStream(std::ostream & outputStream) const {
    outputStream << GetClassName() << ": MailBox \""
                 << this->GetMailBoxName()
                 << "\" for command(void) with result \"" << this->Name
                 << "\" currently " << (this->IsEnabled() ? "enabled" : "disabled");
}

// Force instantiation of these two types
template class mtsCommandQueuedVoidReturnBase<mtsCommandVoidReturn>;
template class mtsCommandQueuedVoidReturnBase<mtsCommandRead>;
