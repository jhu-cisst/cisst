// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2014 Johns Hopkins University

#include <cisstMultiTask/mtsCommandRead.h>


mtsCommandRead::mtsCommandRead(void):
    BaseType()
{}


mtsCommandRead::mtsCommandRead(const std::string & name):
    BaseType(name),
    ArgumentPrototype(0)
{
}


mtsCommandRead::mtsCommandRead(const mtsCallableRead & callable,
                               const std::string & name,
                               const mtsGenericObject * argumentPrototype):
    BaseType(name),
    Callable(callable),
    ArgumentPrototype(argumentPrototype)
{
}


mtsCommandRead::~mtsCommandRead()
{
    delete this->ArgumentPrototype;
}


mtsExecutionResult mtsCommandRead::Execute(mtsGenericObject & argument)
{
    if (this->IsEnabled()) {
        return this->Callable(argument);
    }
    return mtsExecutionResult::COMMAND_DISABLED;
}


const mtsCallableRead & mtsCommandRead::GetCallable(void) const
{
    return this->Callable;
}


const mtsGenericObject * mtsCommandRead::GetArgumentPrototype(void) const
{
    return this->ArgumentPrototype;
}


const mtsGenericObject * mtsCommandRead::GetResultPrototype(void) const
{
    return this->ArgumentPrototype;
}


size_t mtsCommandRead::NumberOfArguments(void) const
{
    return 1;
}


bool mtsCommandRead::Returns(void) const
{
    return false;
}


void mtsCommandRead::ToStream(std::ostream & outputStream) const
{
    outputStream << "mtsCommandRead: ";
    if (this->Callable) {
        outputStream << this->Name << "(" << this->GetArgumentPrototype()->Services()->GetName() << "&) const currently "
                     << (this->IsEnabled() ? "enabled" : "disabled");
    } else {
        outputStream << "not associated to a callable object";
    }
}
