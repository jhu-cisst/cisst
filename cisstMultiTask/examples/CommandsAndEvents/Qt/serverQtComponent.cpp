// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-10-26
//
// Copyright (c) 2009 Johns Hopkins University

#include "serverQtComponent.h"

#include <cisstMultiTask/mtsInterfaceProvided.h>

CMN_IMPLEMENT_SERVICES(serverQtComponent);


serverQtComponent::serverQtComponent(const std::string & componentName):
    mtsComponent(componentName),
    VoidCounter(0),
    ReadValue(0),
    QualifiedReadValue(0)
{
    // create the cisstMultiTask interface with commands and events
    mtsInterfaceProvided * provided = AddInterfaceProvided("Provided");
    if (provided) {
        provided->AddCommandVoid(&serverQtComponent::Void, this, "Void");
        provided->AddCommandWrite(&serverQtComponent::Write, this, "Write");
        provided->AddCommandRead(&serverQtComponent::Read, this, "Read");
        provided->AddCommandQualifiedRead(&serverQtComponent::QualifiedRead, this, "QualifiedRead");
        provided->AddEventVoid(EventVoid, "EventVoid");
        provided->AddEventWrite(EventWrite, "EventWrite", mtsInt());
    }

    // create the user interface
    ServerWidget.setupUi(&CentralWidget);
    MainWindow.setCentralWidget(&CentralWidget);
    MainWindow.setWindowTitle(QString::fromStdString(componentName));
    MainWindow.show();

    // connect Qt signals to slots
    QObject::connect(this, SIGNAL(VoidQSignal(int)),
                     ServerWidget.VoidValue, SLOT(setNum(int)));
    QObject::connect(this, SIGNAL(WriteQSignal(int)),
                     ServerWidget.WriteValue, SLOT(setNum(int)));
    QObject::connect(ServerWidget.ReadSlider, SIGNAL(valueChanged(int)),
                     this, SLOT(ReadQSlot(int)));
    QObject::connect(ServerWidget.ReadSlider, SIGNAL(valueChanged(int)),
                     ServerWidget.ReadValue, SLOT(setNum(int)));
    QObject::connect(ServerWidget.QualifiedReadSlider, SIGNAL(valueChanged(int)),
                     this, SLOT(QualifiedReadQSlot(int)));
    QObject::connect(ServerWidget.QualifiedReadSlider, SIGNAL(valueChanged(int)),
                     ServerWidget.QualifiedReadValue, SLOT(setNum(int)));
    QObject::connect(ServerWidget.EventVoidButton, SIGNAL(clicked()),
                     this, SLOT(EventVoidQSlot()));
    QObject::connect(ServerWidget.EventWriteSlider, SIGNAL(sliderMoved(int)),
                     this, SLOT(EventWriteQSlot(int)));
    QObject::connect(ServerWidget.EventWriteSlider, SIGNAL(valueChanged(int)),
                     ServerWidget.EventWriteValue, SLOT(setNum(int)));
}


void serverQtComponent::Void(void)
{
    VoidCounter++;
    emit VoidQSignal(VoidCounter);
}


void serverQtComponent::Write(const mtsInt & data)
{
    emit WriteQSignal(data.Data);
}


void serverQtComponent::Read(mtsInt & placeHolder) const
{
    placeHolder.Data = ReadValue;
}


void serverQtComponent::QualifiedRead(const mtsInt & data, mtsInt & placeHolder) const
{
    placeHolder.Data = data.Data + QualifiedReadValue;
}


void serverQtComponent::ReadQSlot(int newValue)
{
    ReadValue = newValue;
}


void serverQtComponent::QualifiedReadQSlot(int newValue)
{
    QualifiedReadValue = newValue;
}


void serverQtComponent::EventVoidQSlot(void)
{
    EventVoid();
}


void serverQtComponent::EventWriteQSlot(int newValue)
{
    mtsInt payload;
    payload.Data = newValue;
    EventWrite(payload);
}
