// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-05-02
//
// Copyright (c) 2005-2026 Johns Hopkins University

#include <cisstMultiTask/mtsFunctionWriteReturn.h>
#include <cisstMultiTask/mtsCommandWriteReturn.h>
#include <cisstMultiTask/mtsEventReceiver.h>

mtsFunctionWriteReturn::mtsFunctionWriteReturn():
    Command(0)
{}


mtsFunctionWriteReturn::~mtsFunctionWriteReturn()
{}


bool mtsFunctionWriteReturn::Detach(void)
{
    if (this->IsValid()) {
        this->Command = 0;
        DeleteCompletionCommand();
        return true;
    }
    return false;
}


bool mtsFunctionWriteReturn::IsValid(void) const
{
    return (this->Command != 0);
}


bool mtsFunctionWriteReturn::Bind(CommandType * command)
{
    if (this->Command) {
        CMN_LOG_INIT_WARNING << "Class mtsFunctionWriteReturn: Bind called on already bound function: " << this << std::endl;
    }
    this->Command = command;
    if (this->Command) {
        InitCompletionCommand(this->Command->GetName() + "Result");
    }
    return (command != 0);
}


mtsExecutionResult mtsFunctionWriteReturn::ExecuteGeneric(const mtsGenericObject & argument,
                                                          mtsGenericObject & result) const
{
    if (!Command) {
        return mtsExecutionResult::FUNCTION_NOT_BOUND;
    }
    // If Command is valid (not NULL), then CompletionCommand should also be valid
    CMN_ASSERT(CompletionCommand);
    CompletionCommand->PrepareToWait(result);
    mtsExecutionResult executionResult = Command->Execute(argument, result, CompletionCommand->GetCommand());
    if (executionResult.GetResult() == mtsExecutionResult::COMMAND_QUEUED)
        executionResult = WaitForResult();
    CompletionCommand->ClearWait();
    return executionResult;
}


mtsFunctionWriteReturn::CommandType * mtsFunctionWriteReturn::GetCommand(void) const
{
    return this->Command;
}


const mtsGenericObject * mtsFunctionWriteReturn::GetArgumentPrototype(void) const
{
    if (this->Command) {
        return this->Command->GetArgumentPrototype();
    }
    return 0;
}


const mtsGenericObject * mtsFunctionWriteReturn::GetResultPrototype(void) const
{
    if (this->Command) {
        return this->Command->GetResultPrototype();
    }
    return 0;
}


void mtsFunctionWriteReturn::ToStream(std::ostream & outputStream) const {
    if (this->Command != 0) {
        outputStream << "mtsFunctionWriteReturn for " << *Command;
    } else {
        outputStream << "mtsFunctionWriteReturn not initialized";
    }
}
