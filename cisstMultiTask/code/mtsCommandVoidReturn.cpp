// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-16
//
// Copyright (c) 2010 Johns Hopkins University

#include <cisstMultiTask/mtsCommandVoidReturn.h>
#include <cisstMultiTask/mtsCallableVoidReturnMethod.h>

mtsCommandVoidReturn::mtsCommandVoidReturn(void)
{}


mtsCommandVoidReturn::mtsCommandVoidReturn(const std::string & name):
    BaseType(name)
{}


mtsCommandVoidReturn::mtsCommandVoidReturn(mtsCallableVoidReturnBase * callable,
                                           const std::string & name,
                                           const mtsGenericObject * resultPrototype):
    BaseType(name),
    Callable(callable),
    ResultPrototype(resultPrototype)
{}


mtsCommandVoidReturn::~mtsCommandVoidReturn()
{
    delete this->ResultPrototype;
}


mtsExecutionResult mtsCommandVoidReturn::Execute(mtsGenericObject & result)
{
    if (this->IsEnabled()) {
        return this->Callable->Execute(result);
    }
    return mtsExecutionResult::COMMAND_DISABLED;
}


mtsCallableVoidReturnBase * mtsCommandVoidReturn::GetCallable(void) const
{
    return this->Callable;
}


size_t mtsCommandVoidReturn::NumberOfArguments(void) const
{
    return 0;
}


bool mtsCommandVoidReturn::Returns(void) const
{
    return true;
}


const mtsGenericObject * mtsCommandVoidReturn::GetResultPrototype(void) const
{
    return this->ResultPrototype;
}


void mtsCommandVoidReturn::ToStream(std::ostream & outputStream) const
{
    outputStream << "mtsCommandVoidReturn: ";
    if (this->Callable) {
        outputStream << this->Name << "(" << this->GetResultPrototype()->Services()->GetName() << " &) using "
                     << *Callable << "\" currently "
                     << (this->IsEnabled() ? "enabled" : "disabled");
    } else {
        outputStream << "not associated to a callable object";
    }
}


void mtsCommandVoidReturn::SetResultPrototype(const mtsGenericObject * resultPrototype)
{
    this->ResultPrototype = resultPrototype;
}
