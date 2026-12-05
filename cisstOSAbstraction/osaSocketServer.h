// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Mark Finkelstein, Ali Uneri, Peter Kazanzides
// Created on: 2009-08-17
//
// Copyright (c) 2007-2009 Johns Hopkins University

/*!
  \file
  \brief Declaration of osaSocketServer
  \ingroup cisstOSAbstraction

  This class implements a TCP server capable of handling multiple clients;
  for every client connection, the Accept method returns a new socket that can be
  used to service requests from that client.
  It is initialized as follows:
    \code
    osaSocketServer socketServer;
    socketServer.AssignPort(serverPort);
    socketServer.Listen();
    osaSocket *server;
    do {
        server = socketServer.Accept();
    } while (server != 0);
    \endcode

  \note Please refer to osAbstractionTutorial/sockets for usage examples.
*/

#ifndef _osaSocketServer_h
#define _osaSocketServer_h

#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnLogger.h>
#include <cisstCommon/cmnPortability.h>
#include <cisstOSAbstraction/osaSocket.h>
// always include last
#include <cisstOSAbstraction/osaExport.h>

class CISST_EXPORT osaSocketServer: public cmnGenericObject
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    /*! \brief Default constructor */
    osaSocketServer(void);

    /*! \brief Destructor */
    ~osaSocketServer(void);

    /*! \brief Set the port for receiving data
        \param port The port number
        \return true on success */
    bool AssignPort(unsigned short port);

    /*! \brief Listen for incoming connections
        \return true on success */
    bool Listen(int backlog = 5);

    /*! \brief Accept an incoming connection
        \return Pointer to the accepted socket or 0 on failure */
    osaSocket * Accept(void);

    /*! \brief Close the listening socket  */
    void Close(void);

 protected:

    int ServerSocketFD;
};

CMN_DECLARE_SERVICES_INSTANTIATION(osaSocketServer);

#endif  // _osaSocketServer_h
