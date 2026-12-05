// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-10-26
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _clientQtComponent_h
#define _clientQtComponent_h

#include <cisstMultiTask/mtsComponent.h>

#include <QMainWindow>
#include <QObject>

#include "ui_clientQtWidget.h"


class clientQtComponent : public QObject, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

 public:
    clientQtComponent(const std::string & componentName);
    ~clientQtComponent(void) {};

    void Configure(const std::string & CMN_UNUSED(filename)) override {};

 protected:
    void EventVoidHandler(void);
    void EventWriteHandler(const mtsInt & value);

    Ui::clientQtWidget ClientWidget;
    QWidget CentralWidget;
    QMainWindow MainWindow;

    mtsFunctionVoid Void;
    mtsFunctionWrite Write;
    mtsFunctionRead Read;
    mtsFunctionQualifiedRead QualifiedRead;

    int EventCounter;

 signals:
    void ReadQSignal(int newValue);
    void QualifiedReadQSignal(int newValue);
    void EventQSignal(int newValue);

 public slots:
    void VoidQSlot(void);
    void WriteQSlot(int newValue);
    void ReadQSlot(void);
    void QualifiedReadQSlot(int newValue);
};

CMN_DECLARE_SERVICES_INSTANTIATION(clientQtComponent);

#endif  // _clientQtComponent_h
