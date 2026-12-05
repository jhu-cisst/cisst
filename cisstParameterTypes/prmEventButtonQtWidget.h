// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-11-11
//
// Copyright (c) 2013-2023 Johns Hopkins University

#ifndef _prmEventButtonQtWidget_h
#define _prmEventButtonQtWidget_h

#include <QWidget>
#include <QGridLayout>
#include <QLabel>

#include <cisstMultiTask/mtsComponent.h>
#include <cisstParameterTypes/prmEventButton.h>

// Always include last
#include <cisstParameterTypes/prmExportQt.h>

class prmEventButtonQtWidgetComponent_ButtonData: public QObject {
    Q_OBJECT;
protected:
    std::string Name;
    mtsInterfaceRequired * InterfaceRequired;
    unsigned int Counter;
public:
    prmEventButtonQtWidgetComponent_ButtonData(const std::string & name, mtsInterfaceRequired * interfaceRequired);
    void EventHandler(const prmEventButton & payload);
    QLabel * Widget;
signals:
    void SetValueSignal(QString);
};

class CISST_EXPORT prmEventButtonQtWidgetComponent: public QWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

protected:
    void closeEvent(QCloseEvent *event) override;
    cmnNamedMap<prmEventButtonQtWidgetComponent_ButtonData> ButtonsData;
    QGridLayout * GridLayout;
    unsigned int NumberOfColumns;

public:
    prmEventButtonQtWidgetComponent(const std::string & name);

    void Startup(void) override;
    void SetNumberOfColumns(const size_t nbColumns);
    bool AddEventButton(const std::string & buttonName);
};

CMN_DECLARE_SERVICES_INSTANTIATION(prmEventButtonQtWidgetComponent);

#endif // _prmEventButtonQtWidget_h
