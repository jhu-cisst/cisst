// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-05-14
//
// Copyright (c) 2014-2019 Johns Hopkins University

#include <thread>

#include "counter.h"
#include "user.h"

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstOSAbstraction/osaSleep.h>

using namespace std::chrono_literals;

int main(int CMN_UNUSED(argc), char ** CMN_UNUSED(argv))
{
    // log configuration
    cmnLog::SetLevel(spdlog::level::trace);
    cmnLog::SetDefaultLogFileLevel(spdlog::level::trace);
    cmnLog::AddStdOut(spdlog::level::warn);
    cmnLog::SetLoggerLevel("counter", spdlog::level::trace);
    cmnLog::SetLoggerLevel("user", spdlog::level::trace);

    // [doc-main-start]
    // component manager is a singleton
    mtsManagerLocal * componentManager = mtsManagerLocal::GetInstance();

    // create counter and user components
    counter * counterPointer = new counter("counter", 1.0 * cmn_s);
    user * userPointer = new user("user");

    // add the components to the component manager
    componentManager->AddComponent(counterPointer);
    componentManager->AddComponent(userPointer);

    // connect the components, task.RequiresInterface -> task.ProvidesInterface
    componentManager->Connect("user", "Counter", "counter", "User");

    // create the components
    componentManager->CreateAll();
    componentManager->WaitForStateAll(mtsComponentState::READY, 2.0 * cmn_s);

    // start the periodic Run
    componentManager->StartAll();
    componentManager->WaitForStateAll(mtsComponentState::ACTIVE, 2.0 * cmn_s);

    // loop until the user tells us to quit
    while (!userPointer->Quit) {
        osaSleep(100ms);
    }

    // cleanup
    componentManager->KillAll();
    componentManager->WaitForStateAll(mtsComponentState::FINISHED, 2.0 * cmn_s);

    componentManager->Cleanup();

    delete counterPointer;
    delete userPointer;
    // [doc-main-end]

    // stop all logs
    cmnLog::Shutdown();
    return 0;
}
