// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _mtsQtWidgetInterfaceRequired_h
#define _mtsQtWidgetInterfaceRequired_h

#include <QWidget>
class mtsQtFunctionListContainerWidget;

#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

class CISST_EXPORT mtsQtWidgetInterfaceRequired: public QWidget, public cmnGenericObject
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    mtsQtWidgetInterfaceRequired(mtsInterfaceProvided * interfaceProvided,
                                 mtsInterfaceRequired * executionInterface = 0);

 private:
    mtsInterfaceRequired * ExecutionInterface;
    mtsQtFunctionListContainerWidget * FunctionsWidget;

    void CreateWidgets(mtsInterfaceProvided & interfaceProvided, mtsInterfaceRequired & executionInterface);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetInterfaceRequired);

#endif // _mtsQtWidgetInterfaceRequired_h
