// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2010-09-01
//
// Copyright (c) 2010-2026 Johns Hopkins University

#include <cisstMultiTask/mtsParameterTypes.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>

mtsDescriptionConnection::mtsDescriptionConnection(
    const std::string & clientComponentName, const std::string & clientInterfaceRequiredName,
    const std::string & serverComponentName, const std::string & serverInterfaceProvidedName)
{
    Client.ComponentName = clientComponentName;
    Client.InterfaceName = clientInterfaceRequiredName;
    Server.ComponentName = serverComponentName;
    Server.InterfaceName = serverInterfaceProvidedName;
}

void mtsDescriptionConnection::Init(void)
{
    Client.ComponentName.clear();
    Client.InterfaceName.clear();
    Server.ComponentName.clear();
    Server.InterfaceName.clear();
}

//-----------------------------------------------------------------------------
// AddObserverList
// Shouldn't need to serialize or deserialize this class, or even print it out
std::string mtsEventHandlerList::HumanReadable(void) const
{
    return "EventHandlerList";
}

void mtsEventHandlerList::SerializeBinary(std::ostream &) const
{
    cmnThrow("Process-local pointers cannot be serialized");
}

void mtsEventHandlerList::DeSerializeBinary(std::istream &, const cmnDataFormat &, const cmnDataFormat &)
{
    cmnThrow("Process-local pointers cannot be serialized");
}
