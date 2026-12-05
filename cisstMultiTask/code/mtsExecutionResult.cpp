// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-14
//
// Copyright (c) 2010 Johns Hopkins University

#include <cisstMultiTask/mtsExecutionResult.h>
#include <iostream>


const mtsExecutionResult & mtsExecutionResult::operator = (const Enum & value)
{
    this->SetValue(value);
    return *this;
}


const std::string mtsExecutionResult::ToString(const Enum & value)
{
    return cmnData<mtsExecutionResult::Enum>::HumanReadable(value);
}


bool mtsExecutionResult::operator == (const mtsExecutionResult & result) const
{
    return (this->Value() == result.Value());
}


bool mtsExecutionResult::operator != (const mtsExecutionResult & result) const
{
    return !(*this == result);
}


bool mtsExecutionResult::IsOK(void) const
{
    return ((this->Value() == COMMAND_SUCCEEDED) || (this->Value() == COMMAND_QUEUED));
}


mtsExecutionResult::operator bool (void) const
{
    return this->IsOK();
}
