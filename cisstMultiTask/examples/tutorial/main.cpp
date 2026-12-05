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
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    // get all messages to log file
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cout, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);
    // specify a higher, more verbose log level for these classes
    cmnLogger::SetMaskClass("counter", CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskClass("user", CMN_LOG_ALLOW_ALL);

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
    cmnLogger::SetMask(CMN_LOG_ALLOW_NONE);
    return 0;
}
