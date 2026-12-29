// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2020-05-13
//
// Copyright (c) 2020 Johns Hopkins University

#ifndef _mtsDelayedConnections_h
#define _mtsDelayedConnections_h

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <list>

// Always include last!
#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsDelayedConnections {
 public:
    void Add(const std::string & clientComponentName,
             const std::string & clientInterfaceName,
             const std::string & serverComponentName,
             const std::string & serverInterfaceName);
    void Connect(const bool purge = true);

    class ConnectionType {
    public:
        inline ConnectionType(const std::string & clientComponentName,
                              const std::string & clientInterfaceName,
                              const std::string & serverComponentName,
                              const std::string & serverInterfaceName):
            ClientComponentName(clientComponentName),
            ClientInterfaceName(clientInterfaceName),
            ServerComponentName(serverComponentName),
            ServerInterfaceName(serverInterfaceName)
        {}
        std::string ClientComponentName;
        std::string ClientInterfaceName;
        std::string ServerComponentName;
        std::string ServerInterfaceName;
    };

 protected:
    typedef std::list<ConnectionType> ConnectionsType;
    ConnectionsType Connections;
};

inline bool operator==(const mtsDelayedConnections::ConnectionType & left,
                       const mtsDelayedConnections::ConnectionType & right)
{
    return (left.ClientComponentName == right.ClientComponentName)
        && (left.ClientInterfaceName == right.ClientInterfaceName)
        && (left.ServerComponentName == right.ServerComponentName)
        && (left.ServerInterfaceName == right.ServerInterfaceName);
}

#endif // _mtsDelayedConnections_h
