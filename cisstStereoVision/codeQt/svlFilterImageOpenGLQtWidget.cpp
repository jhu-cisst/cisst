// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2011-02-18
//
// Copyright (c) 2011 Johns Hopkins University

#include <QtGui>
#include <QtOpenGL>
#include <QTime>
#include <QImage>

#include <math.h>
#include <QImage>
#include <cisstStereoVision/svlFilterImageOpenGLQtWidget.h>


CMN_IMPLEMENT_SERVICES(svlFilterImageOpenGLQtWidget);


svlFilterImageOpenGLQtWidget::svlFilterImageOpenGLQtWidget(QWidget * parent):
    svlQtOpenGLWidgetBase(parent),
    svlFilterImageOpenGL(),
    ToolTipEnabled(false)
{
    QObject::connect(this, SIGNAL(QSignalUpdateGL()), this, SLOT(update()));
    setMouseTracking(true);  //enables mouse events if button is not pressed
}


svlFilterImageOpenGLQtWidget::~svlFilterImageOpenGLQtWidget()
{
    makeCurrent();
    Release();
}


void svlFilterImageOpenGLQtWidget::initializeGL()
{
    this->RenderInitialize();
}


void svlFilterImageOpenGLQtWidget::paintGL()
{
    this->Render();
}


void svlFilterImageOpenGLQtWidget::resizeGL(int width, int height)
{
    this->RenderResize(width, height);
}


void svlFilterImageOpenGLQtWidget::mousePressEvent(QMouseEvent * event)
{
    LastPosition = event->pos();
}


void svlFilterImageOpenGLQtWidget::mouseMoveEvent(QMouseEvent * event)
{
    int dx = event->x() - LastPosition.x();
    int dy = event->y() - LastPosition.y();



    if (event->buttons() & Qt::LeftButton) {

    }

    else if (event->buttons() & Qt::RightButton) {

    }
    LastPosition = event->pos();

    if (ToolTipEnabled) {
        QString posStr;
        if (IsInitialized() && GetWindowWidth() != 0  && GetWindowHeight() != 0) {
            int iw = GetImageWidth() * (double)LastPosition.x() / (double) this->GetWindowWidth();
            int ih = GetImageHeight() * (double)LastPosition.y() / (double) this->GetWindowHeight();
            posStr = QString::number(iw) + QString(",") + QString::number(ih);
        }
        else {
            posStr = QString::number(LastPosition.x()) + QString(",") + QString::number(LastPosition.y());
        }
        QToolTip::showText(event->globalPos(),posStr,this, this->rect());
    }
}


void svlFilterImageOpenGLQtWidget::PostProcess(void)
{
    emit QSignalUpdateGL();
}


void svlFilterImageOpenGLQtWidget::QSlotSwapRGB(){

    if (GetByteOrderRGB() == RGB_Order)
        SetByteOrderRGB(BGR_Order);
    else
        SetByteOrderRGB(RGB_Order);

    CMN_LOG_CLASS_RUN_VERBOSE<<"Swapped RGB"<<std::endl;

}
