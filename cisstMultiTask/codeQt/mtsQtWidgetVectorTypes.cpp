// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011 Johns Hopkins University

#include <cisstMultiTask/mtsQtWidgetVectorTypes.h>
#include <cisstMultiTask/mtsVector.h>

#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>


// -- mtsDoubleVec
mtsQtWidgetDoubleVecRead::mtsQtWidgetDoubleVecRead(void):
    mtsQtWidgetGenericObjectRead()
{
    VectorWidget = new vctQtWidgetDynamicVectorDoubleRead();
    Layout->addWidget(VectorWidget);
    Layout->addStretch();
}

bool mtsQtWidgetDoubleVecRead::SetValue(const mtsGenericObject & value)
{
    const mtsDoubleVec * doubleVecData = dynamic_cast<const mtsDoubleVec *>(&value);
    if (doubleVecData) {
        return VectorWidget->SetValue(*doubleVecData);
    }
    return false;
}

mtsQtWidgetDoubleVecWrite::mtsQtWidgetDoubleVecWrite(void):
    mtsQtWidgetGenericObjectWrite()
{
    VectorWidget = new vctQtWidgetDynamicVectorDoubleWrite();
    Layout->addWidget(VectorWidget);
    Layout->addStretch();
}

bool mtsQtWidgetDoubleVecWrite::SetValue(const mtsGenericObject & value)
{
    const mtsDoubleVec * doubleVecData = dynamic_cast<const mtsDoubleVec *>(&value);
    if (doubleVecData) {
        return VectorWidget->SetValue(*doubleVecData);
    }
    return false;
}

bool mtsQtWidgetDoubleVecWrite::GetValue(mtsGenericObject & placeHolder) const
{
    mtsDoubleVec * doubleVecData = dynamic_cast<mtsDoubleVec *>(&placeHolder);
    if (doubleVecData) {
        return VectorWidget->GetValue(*doubleVecData);
    }
    return false;
}


// -- mtsBoolVec
mtsQtWidgetBoolVecRead::mtsQtWidgetBoolVecRead(void):
    mtsQtWidgetGenericObjectRead()
{
    VectorWidget = new vctQtWidgetDynamicVectorBoolRead();
    Layout->addWidget(VectorWidget);
    Layout->addStretch();
}

bool mtsQtWidgetBoolVecRead::SetValue(const mtsGenericObject & value)
{
    const mtsBoolVec * boolVecData = dynamic_cast<const mtsBoolVec *>(&value);
    if (boolVecData) {
        return VectorWidget->SetValue(*boolVecData);
    }
    return false;
}

mtsQtWidgetBoolVecWrite::mtsQtWidgetBoolVecWrite(void):
    mtsQtWidgetGenericObjectWrite()
{
    VectorWidget = new vctQtWidgetDynamicVectorBoolWrite();
    Layout->addWidget(VectorWidget);
    Layout->addStretch();
}

bool mtsQtWidgetBoolVecWrite::SetValue(const mtsGenericObject & value)
{
    const mtsBoolVec * boolVecData = dynamic_cast<const mtsBoolVec *>(&value);
    if (boolVecData) {
        return VectorWidget->SetValue(*boolVecData);
    }
    return false;
}

bool mtsQtWidgetBoolVecWrite::GetValue(mtsGenericObject & placeHolder) const
{
    mtsBoolVec * boolVecData = dynamic_cast<mtsBoolVec *>(&placeHolder);
    if (boolVecData) {
        return VectorWidget->GetValue(*boolVecData);
    }
    return false;
}
