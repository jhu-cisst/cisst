// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2020-05-13
//
// Copyright (c) 2020 Johns Hopkins University

#include <cisstMultiTask/mtsDelayedConnections.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>

void mtsDelayedConnections::Add(const std::string & clientComponentName,
                                const std::string & clientInterfaceName,
                                const std::string & serverComponentName,
                                const std::string & serverInterfaceName)
{
    ConnectionType newConnection(clientComponentName,
                                 clientInterfaceName,
                                 serverComponentName,
                                 serverInterfaceName);
    ConnectionsType::const_iterator found = std::find(Connections.begin(),
                                                      Connections.end(),
                                                      newConnection);
    if (found == Connections.end()) {
        Connections.push_back(newConnection);
    }
}

void mtsDelayedConnections::Connect(const bool purge)
{
    mtsComponentManager * componentManager = mtsComponentManager::GetInstance();
    const ConnectionsType::const_iterator end = Connections.end();
    ConnectionsType::const_iterator connection;
    for (connection = Connections.begin();
         connection != end;
         ++connection) {
        componentManager->Connect(connection->ClientComponentName,
                                  connection->ClientInterfaceName,
                                  connection->ServerComponentName,
                                  connection->ServerInterfaceName);
    }
    if (purge) {
        Connections.clear();
    }
}
