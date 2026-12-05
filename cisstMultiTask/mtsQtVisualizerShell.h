// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda
// Created on: 2012-05-14
//
// Copyright (c) 2012-2026 Johns Hopkins University

#ifndef _mtsQtVisualizerShell_h
#define _mtsQtVisualizerShell_h

#include <QWidget>

#include <eigenqt/Plot2DWidget.h>

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

class CISST_EXPORT mtsQtVisualizerShell: public QWidget
{
    Q_OBJECT;

public:
    mtsQtVisualizerShell(mtsManagerLocal * componentManager, EigenQt::Plot2DWidget * visualizer = 0, QWidget * parent = 0);

private:
    EigenQt::Plot2DWidget * Visualizer;
};

#endif
