// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011 Johns Hopkins University

#include <cisstMultiTask/mtsQtWidgetGenericObject.h>
#include <cisstMultiTask/mtsGenericObjectProxy.h>

#include <QHBoxLayout>


mtsQtWidgetGenericObjectRead::mtsQtWidgetGenericObjectRead(void):
    QWidget()
{
    Layout = new QHBoxLayout();
    Layout->setContentsMargins(0, 0, 0, 0);
    setLayout(Layout);
    setFocusPolicy(Qt::StrongFocus);
}

mtsQtWidgetGenericObjectWrite::mtsQtWidgetGenericObjectWrite(void):
    mtsQtWidgetGenericObjectRead()
{
}
