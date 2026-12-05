// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011 Johns Hopkins University

#include "TestComponent.h"

#include <cisstMultiTask/mtsQtWidgetComponent.h>

#include <QApplication>
#include <QMainWindow>

#include <cisstMultiTask/mtsTaskManager.h>

int main(int argc, char** argv)
{
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskFunction(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskClassMatching("mts", CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cerr, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);

    mtsComponentManager * manager = mtsComponentManager::GetInstance();
    TestComponent * testComponent = new TestComponent();
    testComponent->Configure("");
    manager->AddComponent(testComponent);

    QApplication app(argc, argv);

    mtsQtWidgetComponent * componentWidget = new mtsQtWidgetComponent("QtWidgetComponent");
    componentWidget->CreateWidgetsForComponent(*testComponent);
    QMainWindow win;
    win.setCentralWidget(componentWidget);
    win.show();

    manager->CreateAll();
    manager->WaitForStateAll(mtsComponentState::READY, 5.0 * cmn_s);
    manager->StartAll();
    manager->WaitForStateAll(mtsComponentState::ACTIVE, 5.0 * cmn_s);

    app.exec();

    return 0;
}
