// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ali Uneri
// Created on: 2010-01-30
//
// Copyright (c) 2007-2009 Johns Hopkins University

#include <chrono>
#include <thread>

#include <cisstOSAbstraction/osaSleep.h>
#include <cisstOSAbstraction/osaSocket.h>
#include <cisstOSAbstraction/osaSocketServer.h>

#include "osaSocketTest.h"

using namespace std::chrono_literals;

void osaSocketTest::TestUDP(void)
{
    osaSocket serverSocket(osaSocket::UDP);
    osaSocket clientSocket(osaSocket::UDP);

    bool success;
    int bytes;
    char buffer[512];

    success = serverSocket.AssignPort(1234);
    CPPUNIT_ASSERT(success);

    clientSocket.SetDestination("127.0.0.1", 1234);

    bytes = clientSocket.Send("testing");
    CPPUNIT_ASSERT_EQUAL(7, bytes);

    osaSleep(10ms);

    buffer[0] = '\0';
    bytes = serverSocket.Receive(buffer, sizeof(buffer));
    CPPUNIT_ASSERT_EQUAL(7, bytes);
    CPPUNIT_ASSERT(strcmp("testing", buffer) == 0);
}


void osaSocketTest::TestTCP(void)
{
    osaSocketServer server;
    osaSocket * serverSocket;
    osaSocket clientSocket;

    bool success;
    int bytes;
    char buffer[512];

    int trials = 10;
    do {
        trials--;
        success = server.AssignPort(1234);
    } while(!success && trials);

    if (trials == 0) {
        CPPUNIT_FAIL("could not assign port");
        return;
    }

    success = server.Listen();
    CPPUNIT_ASSERT(success);

    success = clientSocket.Connect("127.0.0.1", 1234);
    CPPUNIT_ASSERT(success);

    serverSocket = server.Accept();
    CPPUNIT_ASSERT(serverSocket);

    bytes = clientSocket.Send("testing");
    CPPUNIT_ASSERT_EQUAL(7, bytes);

    osaSleep(10ms);

    buffer[0] = '\0';
    bytes = serverSocket->Receive(buffer, sizeof(buffer));
    CPPUNIT_ASSERT_EQUAL(7, bytes);
    CPPUNIT_ASSERT(strcmp("testing", buffer) == 0);

//    clientSocket.Close();
//
//    osaSleep(1s);
//
//    bytes = serverSocket->Send("testing");
//    CPPUNIT_ASSERT_EQUAL(-1, bytes);
//
//    bytes = clientSocket.Send("testing");
//    CPPUNIT_ASSERT_EQUAL(-1, bytes);
//
//    success = clientSocket.Connect("127.0.0.1", 1234);
//    CPPUNIT_ASSERT(success);
//
//    delete serverSocket;
//    serverSocket = server.Accept();
//    CPPUNIT_ASSERT(serverSocket);
//
//    bytes = clientSocket.Send("testing");
//    CPPUNIT_ASSERT_EQUAL(7, bytes);
//
//    osaSleep(10ms);
//
//    buffer[0] = '\0';
//    bytes = serverSocket->Receive(buffer, sizeof(buffer));
//    CPPUNIT_ASSERT_EQUAL(7, bytes);
//    CPPUNIT_ASSERT(strcmp("testing", buffer) == 0);
}

CPPUNIT_TEST_SUITE_REGISTRATION(osaSocketTest);
