// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2007-2026 Johns Hopkins University

#include <cisstMultiTask/mtsFunctionRead.h>
#include <cisstMultiTask/mtsCommandRead.h>
#include <cisstMultiTask/mtsEventReceiver.h>


mtsFunctionRead::mtsFunctionRead(void):
    Command(0)
{}


mtsFunctionRead::~mtsFunctionRead()
{}


bool mtsFunctionRead::Detach(void) {
    if (this->IsValid()) {
        Command = 0;
        DeleteCompletionCommand();
        return true;
    }
    return false;
}


bool mtsFunctionRead::IsValid(void) const {
    return (this->Command != 0);
}


bool mtsFunctionRead::Bind(CommandType * command) {
    Command = command;
    if (Command) {
        InitCompletionCommand(Command->GetName() + "Blocking");
    }
    return (command != 0);
}


mtsExecutionResult mtsFunctionRead::ExecuteGeneric(mtsGenericObject & argument) const
{
    if (!Command) {
        return mtsExecutionResult::FUNCTION_NOT_BOUND;
    }
    mtsExecutionResult executionResult;
    // If Command is valid (not NULL), then CompletionCommand should also be valid
    CMN_ASSERT(CompletionCommand);
    CompletionCommand->PrepareToWait(argument);
    executionResult = Command->Execute(argument, CompletionCommand->GetCommand());
    if (executionResult.GetResult() == mtsExecutionResult::COMMAND_QUEUED)
        executionResult = WaitForResult();
    CompletionCommand->ClearWait();
    return executionResult;
}


mtsCommandRead * mtsFunctionRead::GetCommand(void) const {
    return Command;
}


const mtsGenericObject * mtsFunctionRead::GetArgumentPrototype(void) const
{
    if (this->Command) {
        return this->Command->GetArgumentPrototype();
    }
    return 0;
}


void mtsFunctionRead::ToStream(std::ostream & outputStream) const
{
    if (this->Command) {
        outputStream << "mtsFunctionRead for " << *Command;
    } else {
        outputStream << "mtsFunctionRead not initialized";
    }
}
