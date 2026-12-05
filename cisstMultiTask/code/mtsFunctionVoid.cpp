// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2007-2026 Johns Hopkins University

#include <cisstMultiTask/mtsFunctionVoid.h>
#include <cisstMultiTask/mtsCommandVoid.h>
#include <cisstMultiTask/mtsEventReceiver.h>


mtsFunctionVoid::mtsFunctionVoid():
    Command(0)
{}


mtsFunctionVoid::~mtsFunctionVoid()
{}


bool mtsFunctionVoid::Detach(void)
{
    if (this->IsValid()) {
        this->Command = 0;
        DeleteCompletionCommand();
        return true;
    }
    return false;
}


bool mtsFunctionVoid::IsValid(void) const
{
    return (this->Command != 0);
}


bool mtsFunctionVoid::Bind(CommandType * command)
{
    if (this->Command) {
        CMN_LOG_INIT_WARNING << "Class mtsFunctionVoid: Bind called on already bound function:" << this << std::endl;
    }
    this->Command = command;
    if (this->Command) {
        InitCompletionCommand(this->Command->GetName() + "Blocking");
    }
    return (command != 0);
}


mtsExecutionResult mtsFunctionVoid::Execute(void) const
{
    return Command ? Command->Execute(MTS_NOT_BLOCKING) : mtsExecutionResult::FUNCTION_NOT_BOUND;
}


mtsExecutionResult mtsFunctionVoid::ExecuteBlocking(void) const
{
    if (!Command) {
        return mtsExecutionResult::FUNCTION_NOT_BOUND;
    }
    // If Command is valid (not NULL), then CompletionCommand should also be valid
    CMN_ASSERT(CompletionCommand);
    mtsExecutionResultProxy remoteResult(mtsExecutionResult::UNDEFINED);
    CompletionCommand->PrepareToWait(remoteResult);
    mtsExecutionResult executionResult = Command->Execute(MTS_BLOCKING, CompletionCommand->GetCommand());
    if (executionResult.GetResult() == mtsExecutionResult::COMMAND_QUEUED) {
        executionResult = WaitForResult();
        if (executionResult.GetResult() == mtsExecutionResult::COMMAND_SUCCEEDED) {
            executionResult = remoteResult.GetData();
        }
        else {
            CMN_LOG_RUN_WARNING << "mtsFunctionVoid::ExecuteBlocking: queued execution result = "
                                << executionResult << std::endl;
        }
    }
    else if (executionResult.GetResult() != mtsExecutionResult::COMMAND_SUCCEEDED) {
        CMN_LOG_RUN_WARNING << "mtsFunctionVoid::ExecuteBlocking: execution result = "
                            << executionResult << std::endl;
    }
    CompletionCommand->ClearWait();
    return executionResult;
}


mtsCommandVoid * mtsFunctionVoid::GetCommand(void) const {
    return Command;
}


void mtsFunctionVoid::ToStream(std::ostream & outputStream) const {
    if (this->Command != 0) {
        outputStream << "mtsFunctionVoid for " << *Command;
    } else {
        outputStream << "mtsFunctionVoid not initialized";
    }
}
