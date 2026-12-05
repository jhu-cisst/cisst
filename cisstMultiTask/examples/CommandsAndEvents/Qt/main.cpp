// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-10-26
//
// Copyright (c) 2009-2011 Johns Hopkins University

#include <cisstOSAbstraction/osaThreadedLogFile.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>

#include <QApplication>

#include "clientQtComponent.h"
#include "serverQtComponent.h"
#include "serverWithDelay.h"

int main(int argc, char *argv[])
{
    // log configuration
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cout, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);
    cmnLogger::SetMaskClassMatching("mts", CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskClass("clientQtComponent", CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskClass("serverQtComponent", CMN_LOG_ALLOW_ALL);

    // create a Qt user interface
    QApplication application(argc, argv);

    // create the components with their respective UIs
    serverQtComponent * server = new serverQtComponent("Server");
    serverWithDelay * serverDelay = new serverWithDelay("ServerDelay", 10.0 * cmn_ms);
    serverDelay->SetLatency(1.0 * cmn_s);
    std::cout << "This example uses a delay component, all commands and events are delayed by 1 second" << std::endl;
    clientQtComponent * client = new clientQtComponent("Client");

    // add the components to the component manager
    mtsComponentManager * componentManager = mtsComponentManager::GetInstance();
    componentManager->AddComponent(server);
    componentManager->AddComponent(serverDelay);
    componentManager->AddComponent(client);

    // connect the components, e.g. RequiredInterface -> ProvidedInterface
    componentManager->Connect("Client", "Required",
                              "ServerDelay", "Provided");
    componentManager->Connect("ServerDelay", "Required",
                              "Server", "Provided");

    // create and start all components
    componentManager->CreateAll();
    componentManager->WaitForStateAll(mtsComponentState::READY);
    componentManager->StartAll();
    componentManager->WaitForStateAll(mtsComponentState::ACTIVE);

    // run Qt user interface
    application.exec();

    // kill all components and perform cleanup
    componentManager->KillAll();
    componentManager->WaitForStateAll(mtsComponentState::FINISHED, 2.0 * cmn_s);

    componentManager->Cleanup();
    return 0;
}
