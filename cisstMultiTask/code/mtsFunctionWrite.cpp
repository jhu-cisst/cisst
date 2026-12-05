// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2007-2026 Johns Hopkins University

#include <cisstMultiTask/mtsFunctionWrite.h>
#include <cisstMultiTask/mtsCommandWriteBase.h>
#include <cisstMultiTask/mtsEventReceiver.h>


mtsFunctionWrite::mtsFunctionWrite():
    Command(0)
{}


mtsFunctionWrite::~mtsFunctionWrite()
{}


bool mtsFunctionWrite::Detach(void) {
    if (this->IsValid()) {
        Command = 0;
        DeleteCompletionCommand();
        return true;
    }
    return false;
}


bool mtsFunctionWrite::IsValid(void) const {
    return (this->Command != 0);
}


bool mtsFunctionWrite::Bind(CommandType * command) {
    Command = command;
    if (Command) {
        InitCompletionCommand(Command->GetName() + "Blocking");
    }
    return (command != 0);
}


mtsExecutionResult mtsFunctionWrite::ExecuteGeneric(const mtsGenericObject & argument) const
{
    return Command ? Command->Execute(argument, MTS_NOT_BLOCKING) : mtsExecutionResult::FUNCTION_NOT_BOUND;
}


mtsExecutionResult mtsFunctionWrite::ExecuteBlockingGeneric(const mtsGenericObject & argument) const
{
    if (!Command) {
        return mtsExecutionResult::FUNCTION_NOT_BOUND;
    }
    // If Command is valid (not NULL), then CompletionCommand should also be valid
    CMN_ASSERT(CompletionCommand);
    mtsExecutionResultProxy remoteResult(mtsExecutionResult::UNDEFINED);
    CompletionCommand->PrepareToWait(remoteResult);
    mtsExecutionResult executionResult = Command->Execute(argument, MTS_BLOCKING, CompletionCommand->GetCommand());
    if (executionResult.GetResult() == mtsExecutionResult::COMMAND_QUEUED) {
        executionResult = WaitForResult();
        if (executionResult.GetResult() == mtsExecutionResult::COMMAND_SUCCEEDED) {
            executionResult = remoteResult.GetData();
        }
        else {
            CMN_LOG_RUN_WARNING << "mtsFunctionWrite::ExecuteBlockingGeneric: queued execution result = "
                                << executionResult << std::endl;
        }
    }
    else if (executionResult.GetResult() != mtsExecutionResult::COMMAND_SUCCEEDED) {
        CMN_LOG_RUN_WARNING << "mtsFunctionWrite::ExecuteBlockingGeneric: execution result = "
                            << executionResult << std::endl;
    }
    CompletionCommand->ClearWait();
    return executionResult;
}


mtsFunctionWrite::CommandType * mtsFunctionWrite::GetCommand(void) const {
    return Command;
}


const mtsGenericObject * mtsFunctionWrite::GetArgumentPrototype(void) const
{
    if (this->Command) {
        return this->Command->GetArgumentPrototype();
    }
    return 0;
}


void mtsFunctionWrite::ToStream(std::ostream & outputStream) const
{
    if (this->Command) {
        outputStream << "mtsFunctionWrite for " << *Command;
    } else {
        outputStream << "mtsFunctionWrite not initialized";
    }
}
