// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-11-09
//
// Copyright (c) 2009 Johns Hopkins University

#include "displayQtWidget.h"


displayQtWidget::displayQtWidget(void)
{
    // create the widgets
    Plot = new EigenQt::Plot2DWidget(this);
    // One minute of history at 10 Hz, showing the latest ten seconds.
    Plot->setHistoryDuration(60.0, 10.0);
    Plot->setLiveWindowDuration(10.0);
    EigenQt::Plot2D::Scale * scale = Plot->addScale("Scale");
    DataSignal = scale->addSignal("Data");
    DialAmplitude = new QDial(this);
    LabelAmplitude = new QLabel("Amplitude", this);
    ValueAmplitude = new QLabel("1", this);
    LabelData = new QLabel("Data", this);
    ValueData = new QLabel("0.0", this);

    // configure the widgets
    DialAmplitude->setNotchesVisible(true);
    DialAmplitude->setRange(1, 100);
    LabelAmplitude->setAlignment(Qt::AlignVCenter | Qt::AlignRight);
    LabelData->setAlignment(Qt::AlignVCenter | Qt::AlignRight);

    // create a layout for the widgets
    CentralLayout = new QGridLayout(this);
    CentralLayout->setRowStretch(0, 1);
    CentralLayout->setColumnStretch(1, 1);
    CentralLayout->addWidget(Plot, 0, 0, 1, 2);
    CentralLayout->addWidget(DialAmplitude, 1, 1, 1, 2);
    CentralLayout->addWidget(LabelAmplitude, 2, 0);
    CentralLayout->addWidget(ValueAmplitude, 2, 1);
    CentralLayout->addWidget(LabelData, 3, 0);
    CentralLayout->addWidget(ValueData, 3, 1);

    // connect Qt signals to slots
    QObject::connect(DialAmplitude, SIGNAL(valueChanged(int)),
                     ValueAmplitude, SLOT(setNum(int)));
}
