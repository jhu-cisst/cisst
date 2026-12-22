// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2009
//
// Copyright (c) 2007-2009 Johns Hopkins University

#include <thread>

#include <cisstCommon/cmnLog.h>
#include <cisstCommon/cmnUnits.h>
#include <cisstOSAbstraction/osaSleep.h>
#include <cisstOSAbstraction/osaSocket.h>

using namespace std::chrono_literals;

int main(void)
{
    // log configuration
    cmnLog::SetLevel(spdlog::level::trace);
    cmnLog::AddStdOut(spdlog::level::trace);
    cmnLog::SetLoggerLevel("osaSocket", spdlog::level::trace);
    cmnLog::SetLoggerLevel("osaSocketServer", spdlog::level::trace);

    osaSocket socket(osaSocket::UDP);
    unsigned short port = 1234;
    std::string response;
    bool isServerConnected = false;
    char buffer[512];
    int bytesRead;

    std::cout << "> Listen on port 1234? [y/n] ";
    std::cin >> response;
    if (response.compare("n") == 0) {
        std::cout << "> Enter port: ";
        std::cin >> port;
    }
    while (!socket.AssignPort(port)) {
        std::cout << "Will try again in 5 seconds" << std::endl;
        osaSleep(5s);
    }
    isServerConnected = true;

    std::cout << std::endl
              << "Started server on "
              << osaSocket::GetLocalhostIP() << ":" << port << std::endl
              << std::endl;

    while (isServerConnected) {
        // receive
        bytesRead = socket.Receive(buffer, sizeof(buffer));
        if (bytesRead > 0) {
            for (int i = 0; i < bytesRead; i++) {
                buffer[i] = toupper(buffer[i]);
            }
            buffer[bytesRead] = 0;

            if (strcmp(buffer, "EXIT") == 0) {
                isServerConnected = false;
                continue;
            }

            // send
            socket.Send(buffer);
        }
        osaSleep(100ms);
    }
    socket.Close();

    return 0;
}
