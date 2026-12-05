// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2005-05-02
//
// Copyright (c) 2005-2014 Johns Hopkins University

#include <cisstMultiTask/mtsCommandQueuedVoid.h>
#include <cisstMultiTask/mtsCommandWriteBase.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

mtsCommandQueuedVoid::mtsCommandQueuedVoid(void):
    BaseType(),
    MailBox(0)
{}


mtsCommandQueuedVoid::mtsCommandQueuedVoid(const mtsCallableVoid & callable,
                                           const std::string & name,
                                           mtsMailBox * mailBox,
                                           size_t size):
    BaseType(callable, name),
    MailBox(mailBox),
    BlockingFlagQueue(size, MTS_NOT_BLOCKING),
    FinishedEventQueue()
{
    mtsCommandWriteBase *cmd = 0;
    FinishedEventQueue.SetSize(size, cmd);
}


mtsCommandQueuedVoid * mtsCommandQueuedVoid::Clone(mtsMailBox * mailBox, size_t size) const
{
    return new mtsCommandQueuedVoid(this->Callable, this->Name,
                                    mailBox, size);
}


mtsExecutionResult mtsCommandQueuedVoid::Execute(mtsBlockingType blocking)
{
    return Execute(blocking, 0);
}

mtsExecutionResult mtsCommandQueuedVoid::Execute(mtsBlockingType blocking,
                                                 mtsCommandWriteBase *finishedEventHandler)
{
    // check if this command is enabled
    if (!this->IsEnabled()) {
        return mtsExecutionResult::COMMAND_DISABLED;
    }
    // check if there is a mailbox (i.e. if the command is associated to an interface
    if (!MailBox) {
        CMN_LOG_RUN_ERROR << "Class mtsCommandQueuedVoid: Execute: no mailbox for \""
                          << this->Name << "\"" << std::endl;
        return mtsExecutionResult::COMMAND_HAS_NO_MAILBOX;
    }
    // check if all queues have some space
    if (BlockingFlagQueue.IsFull() || FinishedEventQueue.IsFull()|| MailBox->IsFull()) {
        CMN_LOG_RUN_WARNING << "Class mtsCommandQueuedVoid: Execute: Queue full for \""
                            << this->Name << "\" ["
                            << BlockingFlagQueue.IsFull() << "|"
                            << FinishedEventQueue.IsFull() << "|"
                            << MailBox->IsFull() << "]"
                            << std::endl;
        return mtsExecutionResult::COMMAND_ARGUMENT_QUEUE_FULL;
    }

    // copy the blocking flag to the local storage.
    auto block_reservation = BlockingFlagQueue.Reserve(blocking);
    if (!block_reservation) {
        CMN_LOG_RUN_ERROR << "Class mtsCommandQueuedVoid: Execute: BlockingFlagQueue.Put failed for \""
                          << this->Name << "\"" << std::endl;
        cmnThrow("mtsCommandQueuedVoid: Execute: BlockingFlagQueue.Put failed");
        return mtsExecutionResult::UNDEFINED;
    }
    // copy the finished event to the local storage.
    auto finished_reservation = FinishedEventQueue.Reserve(finishedEventHandler);
    if (!finished_reservation) {
        CMN_LOG_RUN_ERROR << "Class mtsCommandQueuedVoid: Execute: FinishedEventQueue.Put failed for \""
                          << this->Name << "\"" << std::endl;
        cmnThrow("mtsCommandQueuedVoid: Execute: FinishedEventQueue.Put failed");
        return mtsExecutionResult::UNDEFINED;
    }
    // finally try to queue to mailbox
    auto mailbox_reservation = MailBox->Reserve(this);
    if (!mailbox_reservation) {
        CMN_LOG_RUN_ERROR << "Class mtsCommandQueuedVoid: Execute: MailBox.Reserve failed for \""
                          << this->Name << "\"" <<  std::endl;
        cmnThrow("mtsCommandQueuedVoid: Execute: MailBox.Reserve failed");
        return mtsExecutionResult::UNDEFINED;
    }

    block_reservation.commit();
    finished_reservation.commit();
    mailbox_reservation.commit();

    return mtsExecutionResult::COMMAND_QUEUED;
}


mtsBlockingType mtsCommandQueuedVoid::BlockingFlagGet(void)
{
    mtsBlockingType blocking = MTS_NOT_BLOCKING;
    this->BlockingFlagQueue.Get(blocking);
    return blocking;
}


mtsCommandWriteBase *mtsCommandQueuedVoid::FinishedEventGet(void)
{
    mtsCommandWriteBase* finishedEvent = nullptr;
    this->FinishedEventQueue.Get(finishedEvent);
    return finishedEvent;
}


std::string mtsCommandQueuedVoid::GetMailBoxName(void) const
{
    return this->MailBox ? this->MailBox->GetName() : "null pointer!";
}


void mtsCommandQueuedVoid::ToStream(std::ostream & outputStream) const
{
    outputStream << "mtsCommandQueuedVoid: Mailbox \""
                 << this->GetMailBoxName()
                 << "\" for command(void) \"" << this->Name
                 << "\" currently " << (this->IsEnabled() ? "enabled" : "disabled");
}
