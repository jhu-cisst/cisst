// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-09-09
//
// Copyright (c) 2009-2019 Johns Hopkins University

#include <thread>

#include "serverTask.h"
#include "clientTask.h"
#include "configuration.h"

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstOSAbstraction/osaSleep.h>

using namespace std::chrono_literals;

int main(int CMN_UNUSED(argc), char ** CMN_UNUSED(argv))
{
    // log configuration
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cout, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);

    // create our two tasks
    serverTask * server = new serverTask("Server", confServerPeriod);
    clientTask * client = new clientTask("Client", confClientPeriod);

    // add the tasks to the task manager
    mtsManagerLocal * taskManager = mtsManagerLocal::GetInstance();
    taskManager->AddComponent(client);
    taskManager->AddComponent(server);

    // connect the two tasks. The server task provides a provided interface
	// and the client task requires a required interface.
    taskManager->Connect("Client", "Required", "Server", "Provided");

    // create the tasks, i.e. find the commands
    taskManager->CreateAll();
    // start the periodic Run
    taskManager->StartAll();

    while(!client->IsBenchmarkCompleted()) {
        osaSleep(10ms);
    }

    // cleanup
    taskManager->Cleanup();
    taskManager->KillAll();

    // To prevent crash due to CMN_LOG_CLASS (cmnLODOutputMultiplexer).
    osaSleep(0.5s);

    return 0;
}
