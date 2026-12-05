// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-10-22
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _displayQtComponent_h
#define _displayQtComponent_h

#include <cisstMultiTask/mtsFunctionRead.h>
#include <cisstMultiTask/mtsFunctionWrite.h>

#include <QObject>

#include "displayQtWidget.h"

// This class is not a cisst component, but instances of this class
// are part of another cisst component (mainQtComponent).

class displayQtComponent : public QObject
{
    Q_OBJECT;

 public:
    displayQtComponent(void);
    ~displayQtComponent(void) {};

    QWidget * GetWidget(void) {
        return &CentralWidget;
    }

    struct {
       mtsFunctionRead GetData;
       mtsFunctionWrite SetAmplitude;
    } Generator;

 protected:
    displayQtWidget CentralWidget;

    mtsDouble Data;
    mtsDouble AmplitudeData;

 public slots:
    void timerEvent(QTimerEvent * event) override;
    void SetAmplitudeQSlot(int newValue);
};

#endif  // _displayQtComponent_h
