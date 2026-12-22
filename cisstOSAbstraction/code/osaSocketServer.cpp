// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Mark Finkelstein, Ali Uneri, Peter Kazanzides
// Created on: 2009-08-17
//
// Copyright (c) 2007-2019 Johns Hopkins University


#include <cisstOSAbstraction/osaSocketServer.h>

#if (CISST_OS == CISST_WINDOWS)

#include <chrono>
#include <thread>
using namespace std::chrono_literals;

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#define WINSOCKVERSION MAKEWORD(2,2)

#else

#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h> // for close
#if (CISST_OS == CISST_QNX)
#include <sys/select.h>
#endif
#endif

#include <cisstOSAbstraction/osaSleep.h>

osaSocketServer::osaSocketServer(void)
{
    int retval = 0;
#if (CISST_OS == CISST_WINDOWS)
    WSADATA wsaData;
    retval = WSAStartup(WINSOCKVERSION, &wsaData);
    if (retval != 0) {
        cmnLog::Logger()->error("osaSocketServer: WSAStartup failed with error code {}", retval);
        return;
    }
#endif

    ServerSocketFD = socket(PF_INET, SOCK_STREAM, 0);
    if (ServerSocketFD == INVALID_SOCKET) {
        cmnLog::Logger()->error("osaSocketServer: failed to create a socket");
    }
    cmnLog::Logger()->info("osaSocketServer: created socket server {}", ServerSocketFD);

    int optval = 1;
    retval = setsockopt(ServerSocketFD, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char *>(&optval), sizeof(optval));
    if (retval == SOCKET_ERROR) {
        cmnLog::Logger()->error("osaSocketServer: failed to set socket options");
    }

    // Change to non-blocking socket
#if (CISST_OS == CISST_WINDOWS)
    unsigned long arg = 1L;
    if (ioctlsocket(ServerSocketFD, FIONBIO, &arg) == SOCKET_ERROR) {
        cmnLog::Logger()->error("osaSocketServer: failed to set socket to non-blocking mode");
    }
#else
    int arg=0;
    if (ioctl(ServerSocketFD, FIONBIO, &arg) == -1 ) {
        cmnLog::Logger()->error("osaSocketServer: failed to set socket to non-blocking mode");
    }
#endif
}


osaSocketServer::~osaSocketServer(void)
{
    Close();
#if (CISST_OS == CISST_WINDOWS)
    WSACleanup();
#endif
}


bool osaSocketServer::AssignPort(unsigned short port)
{
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    int retval = bind(ServerSocketFD, reinterpret_cast<struct sockaddr *>(&serverAddr), sizeof(serverAddr));
    if (retval == SOCKET_ERROR) {
        cmnLog::Logger()->error("AssignPort: failed to bind socket");
        return false;
    }
    return true;
}


bool osaSocketServer::Listen(int backlog)
{
    int retval = listen(ServerSocketFD, backlog);
    if (retval == SOCKET_ERROR) {
        cmnLog::Logger()->error("Listen: failed to listen");
        return false;
    }
    return true;
}


osaSocket * osaSocketServer::Accept(void)
{
    struct sockaddr_in serverAddr;
    socklen_t s = sizeof(serverAddr);
#if (CISST_OS == CISST_WINDOWS)
    int newSocketFD = INVALID_SOCKET;
    for (int numTrials = 0; numTrials < 10; numTrials++) {
        newSocketFD = accept(ServerSocketFD, (struct sockaddr *)&serverAddr, &s);
        if (newSocketFD == INVALID_SOCKET) {
            int err = WSAGetLastError();
            if (err == WSAEWOULDBLOCK) {
                // Resource temporarily unavailable. Try again.
                osaSleep(10ms);
            }
            else {
                cmnLog::Logger()->error("osaSocketServer::Accept failed, error = {}", err);
                break;
            }
        }
        else {
            if (numTrials > 0)
                cmnLog::Logger()->info("osaSocketServer::Accept succeeded after {} retries", numTrials);
            break;
        }
    }
#else
    int newSocketFD = accept(ServerSocketFD, (struct sockaddr *)&serverAddr, &s);
#endif
    if (newSocketFD == INVALID_SOCKET) {
        return 0;
    }
    cmnLog::Logger()->debug("Accept: connection request accepted {}:{}",
                          inet_ntoa(serverAddr.sin_addr), ntohs(serverAddr.sin_port));
    osaSocket * newSocket = new osaSocket(&newSocketFD);
    //connected so set the sockets state to true;
    newSocket->Connected = true;
    //Clients.insert(std::pair<int, osaSocket *>(newSocketFD, newSocket));
    return newSocket;
}


void osaSocketServer::Close(void)
{
    if (ServerSocketFD >= 0) {
#if (CISST_OS == CISST_WINDOWS)
        closesocket(ServerSocketFD);
#else
        close(ServerSocketFD);
#endif
        cmnLog::Logger()->info("Close: closed socket server {}", ServerSocketFD);
        ServerSocketFD = -1;
    }
}
