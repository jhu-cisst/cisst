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
    const std::string & serverComponentName, const std::string & serverInterfaceProvidedName,
    const ConnectionIDType connectionId)
{
    Client.ComponentName = clientComponentName;
    Client.InterfaceName = clientInterfaceRequiredName;
    Server.ComponentName = serverComponentName;
    Server.InterfaceName = serverInterfaceProvidedName;
    ConnectionID         = connectionId;
}

void mtsDescriptionConnection::Init(void)
{
    Client.ComponentName.clear();
    Client.InterfaceName.clear();
    Server.ComponentName.clear();
    Server.InterfaceName.clear();
    ConnectionID = InvalidConnectionID;
}

//-----------------------------------------------------------------------------
// AddObserverList
// Shouldn't need to serialize or deserialize this class, or even print it out
void mtsEventHandlerList::ToStream(std::ostream & outputStream) const
{
    outputStream << "EventHandlerList (ToStream not implemented)" << std::endl;
}

void mtsEventHandlerList::SerializeRaw(std::ostream & outputStream) const
{
    mtsGenericObject::SerializeRaw(outputStream);
    cmnSerializeRaw(outputStream, Provided);
    CMN_LOG_CLASS_RUN_WARNING << "SerializeRaw not implemented" << std::endl;
}

void mtsEventHandlerList::DeSerializeRaw(std::istream & inputStream)
{
    mtsGenericObject::DeSerializeRaw(inputStream);
    cmnDeSerializeRaw(inputStream, Provided);
    CMN_LOG_CLASS_RUN_WARNING << "DeSerializeRaw not implemented" << std::endl;
}
