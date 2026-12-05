// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-04-16
//
// Copyright (c) 2013-2020 Johns Hopkins University

#pragma once
#ifndef _vctForwardDeclarationsQt_h
#define _vctForwardDeclarationsQt_h

#include <cisstVector/vctForwardDeclarations.h>

#include <QtGlobal>
#if QT_VERSION >= 0x050400
#include <QOpenGLWidget>
typedef QOpenGLWidget vctQtOpenGLBaseWidget;
#else
#include <QGLWidget>
typedef QGLWidget vctQtOpenGLBaseWidget;
#endif

template <class _elementType>
class vctQtWidgetDynamicVectorReadFloating;
template <class _elementType>
class vctQtWidgetDynamicVectorReadInteger;

typedef vctQtWidgetDynamicVectorReadFloating<double> vctQtWidgetDynamicVectorDoubleRead;
typedef vctQtWidgetDynamicVectorReadFloating<float> vctQtWidgetDynamicVectorFloatRead;
typedef vctQtWidgetDynamicVectorReadInteger<int> vctQtWidgetDynamicVectorIntRead;
typedef vctQtWidgetDynamicVectorReadInteger<unsigned int> vctQtWidgetDynamicVectorUIntRead;
typedef vctQtWidgetDynamicVectorReadInteger<bool> vctQtWidgetDynamicVectorBoolRead;

template <class _elementType>
class vctQtWidgetDynamicVectorWriteFloating;
template <class _elementType>
class vctQtWidgetDynamicVectorWriteInteger;

typedef vctQtWidgetDynamicVectorWriteFloating<double> vctQtWidgetDynamicVectorDoubleWrite;
typedef vctQtWidgetDynamicVectorWriteFloating<float> vctQtWidgetDynamicVectorFloatWrite;
typedef vctQtWidgetDynamicVectorWriteInteger<int> vctQtWidgetDynamicVectorIntWrite;
typedef vctQtWidgetDynamicVectorWriteInteger<unsigned int> vctQtWidgetDynamicVectorUIntWrite;


class vctQtWidgetDynamicMatrixDoubleRead;

class vctQtWidgetRotationDoubleRead;
class vctQtWidgetFrameDoubleRead;

class vctPlot2DOpenGLQtWidget;

class vctPose3DQtWidget;
class vctVector3DQtWidget;
class vctForceTorqueQtWidget;

#endif  // _vctForwardDeclarationsQt_h
