// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-05-17
//
// Copyright (c) 2013-2023 Johns Hopkins University

#ifndef _mtsSystemQtWidget_h
#define _mtsSystemQtWidget_h

#include <cisstMultiTask/mtsComponent.h>

#include <QTextEdit>

#include <cisstMultiTask/mtsMessageQtWidget.h>
#include <cisstMultiTask/mtsIntervalStatisticsQtWidget.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

// Widget without the component, can be included in another widget
class CISST_EXPORT mtsSystemQtWidget: public QWidget
{
    Q_OBJECT;

public:
    mtsSystemQtWidget(const std::string & name = "mtsSystemQtWidget");
    inline virtual ~mtsSystemQtWidget() {}

    void SetInterfaceRequired(mtsInterfaceRequired * interfaceRequired);
    void setupUi(void);
    void SetValue(const mtsIntervalStatistics & value);

protected:
    mtsMessageQtWidget * QMMessage;
    mtsIntervalStatisticsQtWidget * QMIntervalStatistics;
};

// Widget with a component, can be used directly with cisstMultiTask component manager
class CISST_EXPORT mtsSystemQtWidgetComponent: public mtsSystemQtWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

public:
    mtsSystemQtWidgetComponent(const std::string & componentName, double periodInSeconds = 50.0 * cmn_ms);
    ~mtsSystemQtWidgetComponent() {}

    inline void Configure(const std::string & CMN_UNUSED(filename) = "") override {};
    void Startup(void) override;
    inline void Cleanup(void) override {};

private slots:
    void timerEvent(QTimerEvent * event) override;

private:
    int TimerPeriodInMilliseconds;
    mtsFunctionRead period_statistics;
    mtsIntervalStatistics IntervalStatistics;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsSystemQtWidgetComponent);

#endif // _mtsSystemQtWidget_h
