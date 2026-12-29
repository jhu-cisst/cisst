// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cisstMultiTask/mtsMulticastCommandQualifiedReadOrWrite.h>


template <class _argumentType>
void mtsMulticastCommandQualifiedReadOrWrite<_argumentType>::AddCommand(BaseType * command) {
    if (command) {
        this->Name += std::string("+") + command->Name;
        this->Commands.push_back(command);
    }
}


template <class _argumentType>
mtsExecutionResult mtsMulticastCommandQualifiedReadOrWrite<_argumentType>::Execute(const cmnRegisteredObject & qualifier, ArgumentType argument) {
    int result = static_cast<int>(mtsExecutionResult::DEV_OK);
    for (unsigned int i = 0; i < Commands.size(); i++) {
        result =
            (result << static_cast<int>(mtsExecutionResult::RETURN_TYPE_BIT_SIZE))
            | static_cast<int>(Commands[i]->Execute(qualifier, argument));
    }
    return static_cast<mtsExecutionResult::ReturnType>(result);
}


template <class _argumentType>
void mtsMulticastCommandQualifiedReadOrWrite<_argumentType>::ToStream(std::ostream & out) const {
    out << "Multicast Command Qualified Read or Write:";
    for (unsigned int i = 0; i < Commands.size(); i++) {
        out << " " << Commands[i];
    }
}


// force instantiation for both useful types
template class mtsMulticastCommandQualifiedReadOrWrite<cmnRegisteredObject &>;

