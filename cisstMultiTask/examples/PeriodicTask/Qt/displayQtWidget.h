// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri
// Created on: 2009-11-09
//
// Copyright (c) 2009-2012 Johns Hopkins University

#ifndef _displayQtWidget_h
#define _displayQtWidget_h

#include <QDial>
#include <QGridLayout>
#include <QLabel>
#include <QWidget>
#include <cisstVector/vctPlot2DOpenGLQtWidget.h>


class displayQtWidget: public QWidget
{
    Q_OBJECT;

 public:
    displayQtWidget(void);
    ~displayQtWidget(void) {};

    QDial * DialAmplitude;
    QGridLayout * CentralLayout;
    vctPlot2DOpenGLQtWidget * Plot;
    vctPlot2DBase::Signal * DataSignal;
    QLabel * LabelAmplitude;
    QLabel * ValueAmplitude;
    QLabel * LabelData;
    QLabel * ValueData;
};

#endif  // _displayQtWidget_h
