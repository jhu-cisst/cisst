// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-10-22
//
// Copyright (c) 2009 Johns Hopkins University

#include "displayQtComponent.h"

displayQtComponent::displayQtComponent(void)
{
    // connect Qt signals to slots
    QObject::connect(CentralWidget.DialAmplitude, SIGNAL(valueChanged(int)),
                     this, SLOT(SetAmplitudeQSlot(int)));

    startTimer(100); // in milliseconds 100 = 10 Hz 
}


void displayQtComponent::timerEvent(QTimerEvent * CMN_UNUSED(event))
{
    if (CentralWidget.isHidden()) {
        return;
    }
    Generator.GetData(Data);
    CentralWidget.ValueData->setNum(Data.Data);
    CentralWidget.DataSignal->appendPoint(Eigen::Vector2d(Data.Timestamp(), Data.Data));
    CentralWidget.Plot->update();
}


void displayQtComponent::SetAmplitudeQSlot(int newValue)
{
    AmplitudeData.Data = newValue;
    Generator.SetAmplitude(AmplitudeData);
}
