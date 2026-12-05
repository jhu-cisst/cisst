// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
// Created on: 2008-11-13
//
// Copyright (c) 2008-2010 Johns Hopkins University

#include <cisstMultiTask/mtsInterfaceInput.h>
#include <cisstMultiTask/mtsInterfaceOutput.h>

mtsInterfaceInput::mtsInterfaceInput(const std::string & interfaceName, mtsComponent * component) :
    mtsInterface(interfaceName, component),
    ConnectionID(InvalidConnectionID)
{
}


mtsInterfaceInput::~mtsInterfaceInput()
{
}

const mtsInterfaceOutput * mtsInterfaceInput::GetConnectedInterface(void) const
{
    return InterfaceOutput;
}
