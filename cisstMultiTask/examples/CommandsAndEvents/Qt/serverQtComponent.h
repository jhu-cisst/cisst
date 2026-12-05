// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-10-26
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _serverQtComponent_h
#define _serverQtComponent_h

#include <cisstMultiTask/mtsComponent.h>

#include <QMainWindow>
#include <QObject>

#include "ui_serverQtWidget.h"


class serverQtComponent: public QObject, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

 public:
    serverQtComponent(const std::string & componentName);
    ~serverQtComponent(void) {};

    void Configure(const std::string & CMN_UNUSED(filename)) override {};

 protected:
    void Void(void);
    void Write(const mtsInt & data);
    void Read(mtsInt & placeHolder) const;
    void QualifiedRead(const mtsInt & data, mtsInt & placeHolder) const;
    void SendButtonClickEvent() {
        EventVoid();
    }

    mtsFunctionVoid EventVoid;
    mtsFunctionWrite EventWrite;

    int VoidCounter;
    int ReadValue;
    int QualifiedReadValue;

    QMainWindow MainWindow;
    QWidget CentralWidget;
    Ui::serverQtWidget ServerWidget;

 signals:
    void VoidQSignal(int voidCounter);
    void WriteQSignal(int newValue);

 public slots:
    void ReadQSlot(int newValue);
    void QualifiedReadQSlot(int newValue);
    void EventVoidQSlot(void);
    void EventWriteQSlot(int newValue);
};

CMN_DECLARE_SERVICES_INSTANTIATION(serverQtComponent);

#endif  // _serverQtComponent_h
