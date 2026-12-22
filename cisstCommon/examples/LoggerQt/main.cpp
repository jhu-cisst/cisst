// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-11-16
//
// Copyright (c) 2009-2010 Johns Hopkins University

#include <cisstCommon/cmnLog.h>
#include <cisstCommon/cmnLoggerQtWidget.h>

#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>

int main(int argc, char *argv[])
{
    cmnLog::SetLevel(spdlog::level::trace);
    cmnLog::AddStdOut(spdlog::level::trace);
    cmnLog::Logger()->error("Test");

    // create a Qt user interface
    QApplication application(argc, argv);

    // create a widget to control the logger
    QWidget * mainWidget = new QWidget();
    mainWidget->setWindowTitle("commonTutorial Logger Qt");
    QVBoxLayout * mainLayout = new QVBoxLayout(mainWidget);

    cmnLoggerQtWidget * loggerWidget = new cmnLoggerQtWidget(mainWidget);
    mainLayout->addWidget(loggerWidget->GetWidget());

    // add a quit button
    QPushButton * buttonQuit = new QPushButton("Quit", mainWidget);
    mainLayout->addWidget(buttonQuit);
    QObject::connect(buttonQuit, SIGNAL(clicked()),
                     QApplication::instance(), SLOT(quit()));

    // run Qt user interface
    mainWidget->show();
    application.exec();

    return 0;
}
