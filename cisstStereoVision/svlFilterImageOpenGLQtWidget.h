// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2011-02-18
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _svlFilterImageOpenGLQtWidget_h
#define _svlFilterImageOpenGLQtWidget_h

#include <QtGlobal>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QOpenGLWidget>
typedef QOpenGLWidget svlQtOpenGLWidgetBase;
#else
#include <QGLWidget>
typedef QGLWidget svlQtOpenGLWidgetBase;
#endif
#include <cisstStereoVision/svlFilterImageOpenGL.h>

// Always include last!
#include <cisstStereoVision/svlExportQt.h>

//! this class is useful for embedding an svl stream inside a qt widget
class CISST_EXPORT svlFilterImageOpenGLQtWidget: public svlQtOpenGLWidgetBase, public svlFilterImageOpenGL
{
    Q_OBJECT

    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    svlFilterImageOpenGLQtWidget(QWidget *parent = 0);
    ~svlFilterImageOpenGLQtWidget();
    void SetEnableToolTip(bool enabled) { ToolTipEnabled = enabled;};

 protected:
    // Qt derived methods
    void initializeGL();
    void paintGL();
    void resizeGL(int width, int height);

    // mouse events
    void mousePressEvent(QMouseEvent * event);
    void mouseMoveEvent(QMouseEvent * event);

    // Method to trigger rendering once the svl filter has pushed the
    // data to OpenGL ready structures.
    void PostProcess(void);

 private:
    QPoint LastPosition;
    bool ToolTipEnabled;

 signals:
    void QSignalUpdateGL();

 public slots:
    void QSlotSwapRGB();

};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageOpenGLQtWidget)

#endif // _svlFilterImageOpenGLQtWidget_h
