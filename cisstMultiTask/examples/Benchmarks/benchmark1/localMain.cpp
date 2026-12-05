// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-08-10
//
// Copyright (c) 2009-2019 Johns Hopkins University

#include <thread>

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstOSAbstraction/osaSleep.h>

#include "serverTask.h"
#include "clientTask.h"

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

    // connect the tasks, task.RequiresInterface -> task.ProvidesInterface
    taskManager->Connect("Client", "Required1", "Server", "Provided1");
    taskManager->Connect("Client", "Required2", "Server", "Provided2");

    // create the tasks, i.e. find the commands
    taskManager->CreateAll();
    // start the periodic Run
    taskManager->StartAll();

    // run while the benchmarks are not over
    while (!(client->BenchmarkDone()) || !(server->BenchmarkDone())) {
        osaSleep(10ms);
    }

    // cleanup
    taskManager->KillAll();

    return 0;
}
