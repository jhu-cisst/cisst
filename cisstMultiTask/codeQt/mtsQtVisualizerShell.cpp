// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda
// Created on: 2012-05-14
//
// Copyright (c) 2012-2026 Johns Hopkins University

#include <QHBoxLayout>
#include <QSplitter>

#include <cisstMultiTask/mtsQtScaleAndSignalTool.h>
#include <cisstMultiTask/mtsQtVisualizerShell.h>

mtsQtVisualizerShell::mtsQtVisualizerShell(mtsManagerLocal * componentManager, vctPlot2DOpenGLQtWidget * visualizer, QWidget * parent)
    : QWidget(parent), Visualizer(visualizer)
{
    QLayout * layout = new QHBoxLayout();
    setLayout(layout);

    QSplitter * splitter = new QSplitter();
    layout->addWidget(splitter);

    if(Visualizer == 0) Visualizer = new vctPlot2DOpenGLQtWidget();

    mtsQtScaleAndSignalTool * scaleAndSignalTool = new mtsQtScaleAndSignalTool(componentManager, Visualizer);
    scaleAndSignalTool->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Expanding);
    splitter->addWidget(scaleAndSignalTool);

    Visualizer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    splitter->addWidget(Visualizer);
    //connect(CommandSelector, SIGNAL(CommandSelected(QString)), this, SLOT(SelectCommand));
}
