// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011-2026 Johns Hopkins University

#include "TestComponent.h"

#include <QApplication>
#include <QMainWindow>

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsQtVisualizerShell.h>

int main(int argc, char** argv)
{
    cmnLog::SetLevel(spdlog::level::trace);
    cmnLog::SetDefaultLogFileLevel(spdlog::level::trace);
    cmnLog::AddStdErr(spdlog::level::warn);

    mtsManagerLocal * manager = mtsManagerLocal::GetInstance();
    TestComponent * testComponent = new TestComponent();
    testComponent->Configure("");
    manager->AddComponent(testComponent);

    QApplication app(argc, argv);

    QMainWindow win;
    win.setCentralWidget(new mtsQtVisualizerShell(manager));
    win.show();

    manager->CreateAll();
    manager->WaitForStateAll(mtsComponentState::READY, 5.0 * cmn_s);
    manager->StartAll();
    manager->WaitForStateAll(mtsComponentState::ACTIVE, 5.0 * cmn_s);

    app.exec();

    return 0;
}
