// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-04-20
//
// Copyright (c) 2013-2017 Johns Hopkins University

#include <cisstCommon/cmnUnits.h>
#include <cisstVector/vctQtWidgetFrame.h>
#include <QVBoxLayout>

vctQtWidgetFrameDoubleRead::vctQtWidgetFrameDoubleRead(const DisplayModeType displayMode):
    QWidget()
{
    RotationWidget = new vctQtWidgetRotationDoubleRead(displayMode);
    TranslationWidget = new vctQtWidgetDynamicVectorDoubleRead();
    TranslationWidget->SetPrecision(3);
    Layout = new QVBoxLayout;
    this->setLayout(Layout);
    this->setWindowTitle("vctQtWidgetFrameDoubleRead");
    Layout->setSpacing(1);
    Layout->setContentsMargins(0, 0, 0, 0);
    Layout->addWidget(RotationWidget);
    Layout->addWidget(TranslationWidget);
    // by default, display in millimeters
    mPrismaticFactor = 1.0 / cmn_mm;
}
