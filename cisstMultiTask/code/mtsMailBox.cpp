// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
// Created on: 2007-09-05
//
// Copyright (c) 2007-2019 Johns Hopkins University

#include <cisstCommon/cmnAssert.h>
#include <cisstMultiTask/mtsMailBox.h>
#include <cisstMultiTask/mtsCommandQueuedVoid.h>
#include <cisstMultiTask/mtsCommandQueuedVoidReturn.h>
#include <cisstMultiTask/mtsCommandQueuedWrite.h>
#include <cisstMultiTask/mtsCommandQueuedWriteReturn.h>


mtsMailBox::mtsMailBox(const std::string & name,
                       size_t size,
                       const mtsCallableVoid & postCommandQueuedCallable):
    CommandQueue(size, 0),
    Name(name),
    PostCommandQueuedCallable(postCommandQueuedCallable),
    PostCommandDequeuedCommand(0),
    PostCommandReturnDequeuedCommand(0)
{}


mtsMailBox::~mtsMailBox(void)
{}


const std::string & mtsMailBox::GetName(void) const
{
    return this->Name;
}


mtsMailBox::Reservation mtsMailBox::Reserve(mtsCommandBase * command)
{
    return Reservation(*this, command);
}


// return false if nothing to execute; true otherwise.
bool mtsMailBox::ExecuteNext(void)
{
   mtsCommandBase** slot = CommandQueue.Peek();
   // test for empty queue
   if (!slot) {
       return false;
   }

   // the slot is released by Pop, so keep a copy of the pointer
   mtsCommandBase* const command = *slot;

   mtsCommandQueuedVoid * commandVoid;
   mtsCommandQueuedWriteBase * commandWrite;
   mtsCommandQueuedVoidReturn * commandVoidReturn;
   mtsCommandQueuedWriteReturn * commandWriteReturn;
   mtsCommandQueuedRead * commandRead;
   mtsCommandQueuedQualifiedRead * commandQualifiedRead;

   mtsExecutionResult result;
   mtsGenericObject *resultPointer = 0;
   mtsCommandWriteBase *finishedEvent = 0;

   // TODO BB: yikes! replace with RAII In particular, the command itself should manage removing items from the queues.
   bool isBlocking = false;
   try {
       if (!command->Returns()) {
           switch (command->NumberOfArguments()) {
           case 0:
               commandVoid = dynamic_cast<mtsCommandQueuedVoid *>(command);
               CMN_ASSERT(commandVoid);
               isBlocking = (commandVoid->BlockingFlagGet() == MTS_BLOCKING);
               finishedEvent = commandVoid->FinishedEventGet();
               result = commandVoid->GetCallable()();
               break;
           case 1:
               commandWrite = dynamic_cast<mtsCommandQueuedWriteBase *>(command);
               if (commandWrite) {
                   isBlocking = (commandWrite->BlockingFlagGet() == MTS_BLOCKING);
                   finishedEvent = commandWrite->FinishedEventGet();
                   try {
                       result = commandWrite->GetActualCommand()->Execute(*(commandWrite->ArgumentPeek()), MTS_NOT_BLOCKING);
                   }
                   catch (...) {
                       commandWrite->ArgumentPop();  // Remove from parameter queue
                       throw;
                   }
                   commandWrite->ArgumentPop();  // Remove from parameter queue
               }
               else {
                   // For the Read command, NumberOfArguments() is 1, and Returns() is false.
                   // But, we will handle a queued Read command the same as a queued Void Return
                   commandRead = dynamic_cast<mtsCommandQueuedRead *>(command);
                   CMN_ASSERT(commandRead);
                   resultPointer = commandRead->ReturnGet();
                   finishedEvent = commandRead->FinishedEventGet();
                   result = commandRead->GetCallable()(*resultPointer);
               }
               break;
           case 2:
               // For the Qualified Read command, NumberOfArguments() is 2, and Returns() is false.
               // But, we will handle a queued Qualified Read command the same as a queued Write Return.
               commandQualifiedRead = dynamic_cast<mtsCommandQueuedQualifiedRead *>(command);
               CMN_ASSERT(commandQualifiedRead);
               resultPointer = commandQualifiedRead->ReturnGet();
               finishedEvent = commandQualifiedRead->FinishedEventGet();
               try {
                   result = commandQualifiedRead->GetCallable()( *(commandQualifiedRead->ArgumentPeek()), *resultPointer);
               }
               catch (...) {
                   commandQualifiedRead->ArgumentPop();  // Remove from parameter queue
                   throw;
               }
               commandQualifiedRead->ArgumentPop();  // Remove from parameter queue
               break;
           default:
               cmnLog::Logger()->error("Class mtsMailBox: Invalid parameter in ExecuteNext");
               return false;
           }
       } else {
           switch (command->NumberOfArguments()) {
           case 0:
               commandVoidReturn = dynamic_cast<mtsCommandQueuedVoidReturn *>(command);
               CMN_ASSERT(commandVoidReturn);
               resultPointer = commandVoidReturn->ReturnGet();
               finishedEvent = commandVoidReturn->FinishedEventGet();
               result = commandVoidReturn->GetCallable()(*resultPointer);
               break;
           case 1:
               commandWriteReturn = dynamic_cast<mtsCommandQueuedWriteReturn *>(command);
               CMN_ASSERT(commandWriteReturn);
               resultPointer = commandWriteReturn->ReturnGet();
               finishedEvent = commandWriteReturn->FinishedEventGet();
               try {
                   result = commandWriteReturn->GetCallable()( *(commandWriteReturn->ArgumentPeek()), *resultPointer);
               }
               catch (...) {
                   commandWriteReturn->ArgumentPop();  // Remove from parameter queue
                   throw;
               }
               commandWriteReturn->ArgumentPop();  // Remove from parameter queue
               break;
           default:
               cmnLog::Logger()->error("Class mtsMailBox: Invalid parameter in ExecuteNext");
               return false;
           }
       }
   }
   catch (std::exception & exceptionCaught) {
       cmnLog::Logger()->warn("mtsMailbox \"{}\": ExecuteNext for command \"{}\" caught exception \"{}\"",
                              GetName(), command->GetName(), exceptionCaught.what());
       CommandQueue.Pop();  // Remove command from mailbox queue
       if (resultPointer || isBlocking)
          TriggerFinishedEventIfNeeded(command->GetName(), finishedEvent, resultPointer, result);
       throw;
   }
   catch (...) {
       cmnLog::Logger()->warn("mtsMailbox \"{}\": ExecuteNext for command \"{}\" caught exception, blocking = {}",
                              GetName(), command->GetName(), isBlocking);
       CommandQueue.Pop();  // Remove command from mailbox queue
       if (resultPointer || isBlocking)
           TriggerFinishedEventIfNeeded(command->GetName(), finishedEvent, resultPointer, result);
       throw;
   }
   if (!result.IsOK()) {
       cmnLog::Logger()->warn("mtsMailbox \"{}\": ExecuteNext for command \"{}\" failed, execution result is \"{}\"",
                              GetName(), command->GetName(), result);
   }
   CommandQueue.Pop();  // Remove command from mailbox queue
   if (resultPointer || isBlocking) {
       TriggerFinishedEventIfNeeded(command->GetName(), finishedEvent, resultPointer, result);
   }
   return true;
}


void mtsMailBox::TriggerFinishedEventIfNeeded(const std::string &commandName, mtsCommandWriteBase *finishedEvent,
                                              mtsGenericObject *resultPointer, const mtsExecutionResult &result) const
{
    if (!finishedEvent) { return; }

    mtsExecutionResult evt_result(mtsExecutionResult::COMMAND_SUCCEEDED);
    if (resultPointer) {
        if (resultPointer->Valid() != result.IsOK()) {
            cmnLog::Logger()->warn("TriggerFinishedEventIfNeeded: result valid = {}, result OK = {}, msg = {}, msg type = {}, command name = {}",
                                   resultPointer->Valid(),
                                   result.IsOK(),
                                   mtsExecutionResult::ToString(result.Value()),
                                   resultPointer->Services()->GetName(),
                                   commandName);
        }
        resultPointer->SetValid(result.IsOK());  // Set data valid flag based on execution result
        evt_result = finishedEvent->Execute(*resultPointer, MTS_NOT_BLOCKING);
    } else {
        evt_result = finishedEvent->Execute(mtsExecutionResultProxy(result), MTS_NOT_BLOCKING);
    }

    if (!evt_result.IsOK()) {
        cmnLog::Logger()->error("mtsMailbox: Failed to execute FinishedEvent for command {}, result = {}",
                                commandName, evt_result);
    }
}

void mtsMailBox::SetSize(size_t size)
{
    if (CommandQueue.GetSize() != size) {
        CommandQueue.SetSize(size, 0); // array of null pointers
    }
}


bool mtsMailBox::IsEmpty(void) const
{
    return CommandQueue.IsEmpty();
}


bool mtsMailBox::IsFull(void) const
{
    return CommandQueue.IsFull();
}

size_t mtsMailBox::GetAvailable(void) const
{
    return CommandQueue.GetAvailable();
}

void mtsMailBox::SetPostCommandDequeuedCommand(mtsCommandVoid * command)
{
    this->PostCommandDequeuedCommand = command;
}

mtsCommandVoid *mtsMailBox::GetPostCommandDequeuedCommand(void) const
{
    return this->PostCommandDequeuedCommand;
}

void mtsMailBox::SetPostCommandReturnDequeuedCommand(mtsCommandVoid * command)
{
    this->PostCommandReturnDequeuedCommand = command;
}

mtsCommandVoid *mtsMailBox::GetPostCommandReturnDequeuedCommand(void) const
{
    return this->PostCommandReturnDequeuedCommand;
}
