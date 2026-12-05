// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-04-01
//
// Copyright (c) 2012-2014 Johns Hopkins University

#ifndef _Example_Class_h
#define _Example_Class_h

// include what is needed from cisst
#include <cisstVector/vctTransformationTypes.h>
#include <cisstVector/vctForwardDeclarationsQt.h>

#include <QFrame>
#include <QVBoxLayout>

class ExampleClass: public QObject
{
    Q_OBJECT;
public:
    ExampleClass(void);

protected:
    enum {NUMBER_OF_ELEMENTS = 4};
    QFrame * Frame;
    QVBoxLayout * Layout;
    vctQtWidgetDynamicVectorDoubleRead * DynamicVectorDoubleRead;
    vctQtWidgetDynamicVectorDoubleWrite * DynamicVectorDoubleWriteText;
    vctQtWidgetDynamicVectorDoubleWrite * DynamicVectorDoubleWriteSpinBox;
    vctQtWidgetDynamicVectorDoubleWrite * DynamicVectorDoubleWriteSlider;
    vctQtWidgetDynamicVectorIntRead * DynamicVectorIntRead;
    vctQtWidgetDynamicVectorIntWrite * DynamicVectorIntWriteText;
    vctQtWidgetDynamicVectorIntWrite * DynamicVectorIntWriteSpinBox;
    vctQtWidgetDynamicVectorIntWrite * DynamicVectorIntWriteSlider;
    vctQtWidgetRotationDoubleRead * RotationDoubleRead;
    vctQtWidgetFrameDoubleRead * FrameDoubleRead;
    vctMatRot3 Rotation3D;
    vctFrm3 Frame3D;
protected slots:
    void DoubleTextValueChangedSlot(void);
    void DoubleSpinBoxValueChangedSlot(void);
    void DoubleSliderValueChangedSlot(void);
    void IntTextValueChangedSlot(void);
    void IntSpinBoxValueChangedSlot(void);
    void IntSliderValueChangedSlot(void);
};

#endif // _Example_Class_h
