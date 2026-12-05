// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2007-2026 Johns Hopkins University

/*!
  \file
  \brief Defines a base function object to allow heterogeneous containers of functions.
*/


#include <cisstMultiTask/mtsFunctionBase.h>
#include <cisstMultiTask/mtsEventReceiver.h>
#include <cisstOSAbstraction/osaThreadSignal.h>


mtsFunctionBase::mtsFunctionBase():
    ThreadSignal(nullptr),
    CompletionCommand(nullptr)
{}

// Define once definition of mtsEventReceiverWrite is available
mtsFunctionBase::~mtsFunctionBase() = default;

void mtsFunctionBase::InitCompletionCommand(const std::string &name)
{
    if (!CompletionCommand) {
        CompletionCommand = std::make_unique<mtsEventReceiverWrite>();
    }

    CompletionCommand->SetName(name);
    CompletionCommand->SetThreadSignal(ThreadSignal);
}

void mtsFunctionBase::DeleteCompletionCommand(void)
{
    CompletionCommand = nullptr;
}

void mtsFunctionBase::SetThreadSignal(osaThreadSignal * threadSignal)
{
    this->ThreadSignal = threadSignal;
    if (this->CompletionCommand)
        this->CompletionCommand->SetThreadSignal(this->ThreadSignal);
}

// TODO BB: deprecate/delete?
void mtsFunctionBase::ThreadSignalWait(void) const
{
    if (this->ThreadSignal) {
        this->ThreadSignal->Wait();
    } else {
        CMN_LOG_RUN_WARNING << "mtsFunctionBase::ThreadSignalWait: no thread signal available, function will not block!" << std::endl; 
    }
}

mtsExecutionResult mtsFunctionBase::WaitForResult() const
{
    mtsExecutionResult ret(mtsExecutionResult::UNDEFINED);
    if (CompletionCommand && CompletionCommand->Wait()) {
        ret = CompletionCommand->IsArgValid() ? mtsExecutionResult::COMMAND_SUCCEEDED : mtsExecutionResult::METHOD_OR_FUNCTION_FAILED;
    }
    return ret;
}
