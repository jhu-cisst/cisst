// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda
// Created on: 2012-05-24
//
// Copyright (c) 2012-2026 Johns Hopkins University

#ifndef _mtsQtScaleAndSignalTool_h
#define _mtsQtScaleAndSignalTool_h

#include <QWidget>
#include <QTreeWidget>

#include <cisstVector/vctPlot2DOpenGLQtWidget.h>

#include <cisstMultiTask/mtsManagerLocal.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

class CISST_EXPORT mtsQtScaleAndSignalTool: public QWidget
{
    Q_OBJECT;

public:
    mtsQtScaleAndSignalTool(mtsManagerLocal * componentManager, vctPlot2DOpenGLQtWidget * visualizer, QWidget* parent = 0);

public slots:
    //void AddScale(/*Scale*/);
    //void AddSignal(/*Signal*/);
    //void RemoveScale(/*Scale*/);
    //void RemoveSignal(/*Signal*/);
    //void MoveSignal(/*Scale*/);

private:
    vctPlot2DOpenGLQtWidget * Visualizer;
};

class mtsQtScaleEditor: public QTreeWidget
{
    Q_OBJECT;

public:
    mtsQtScaleEditor(vctPlot2DOpenGLQtWidget * visualizer, QWidget* parent = 0);

    friend class mtsQtScaleAndSignalTool;

private:
    vctPlot2DOpenGLQtWidget * Visualizer;
    int ScaleNameCounter;
    QString CurrentScale;

    void BuildTree(vctPlot2DOpenGLQtWidget * visualizer);

private slots:
    void NewScale();
    void DeleteScale();
    void RenameScale();
    void ShowContextMenu(const QPoint & point);
};

#endif
