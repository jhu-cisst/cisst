// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2011-02-18
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _svlFilterImageQWidget_h
#define _svlFilterImageQWidget_h

#include <QtGlobal>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QOpenGLWidget>
typedef QOpenGLWidget svlQtOpenGLWidgetBase;
#else
#include <QGLWidget>
typedef QGLWidget svlQtOpenGLWidgetBase;
#endif
#include <cisstStereoVision/svlFilterBase.h>

// Always include last!
#include <cisstStereoVision/svlExportQt.h>

//! this class is useful for embedding an svl stream inside a qt widget
class CISST_EXPORT svlFilterImageQtWidget: public svlQtOpenGLWidgetBase, public svlFilterBase
{
    Q_OBJECT

    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    svlFilterImageQtWidget(QWidget *parent = 0);
    ~svlFilterImageQtWidget();

 protected:
    // Qt derived methods
    void initializeGL();
    void paintGL();
    void resizeGL(int width, int height);

    void mousePressEvent(QMouseEvent * event);
    void mouseMoveEvent(QMouseEvent * event);

    void CheckGLError();

 private:
    QPoint LastPosition;
    svlSampleImage * Image;

 protected:
    // svl derived methods
    int Initialize(svlSample * syncInput, svlSample* &syncOutput);
    int Process(svlProcInfo * procInfo, svlSample * syncInput, svlSample* &syncOutput);
    int Release();

 signals:
    void QSignalUpdateGL();

};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageQtWidget)

#endif // _svlFilterImageQWidget_h
