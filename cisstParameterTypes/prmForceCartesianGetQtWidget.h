// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2017-12-12
//
// Copyright (c) 2017-2023 Johns Hopkins University

#ifndef _prmForceCartesianGetQtWidget_h
#define _prmForceCartesianGetQtWidget_h

#include <cisstCommon/cmnUnits.h>
#include <EigenQt/FrameWidget.h>
#include <cisstMultiTask/mtsComponent.h>
#include <cisstParameterTypes/prmForceCartesianGet.h>

#include <QWidget>


// Always include last
#include <cisstParameterTypes/prmExportQt.h>

class QLabel;

class CISST_EXPORT prmForceCartesianGetQtWidget: public QWidget
{
    Q_OBJECT;

public:
    prmForceCartesianGetQtWidget(void);
    ~prmForceCartesianGetQtWidget(void) {};

    inline void setupUi(void) {};

    /*! Set value, this method will update the values displayed in the
      Qt Widget */
    void SetValue(const prmForceCartesianGet & newValue);

protected:
    EigenQt::WrenchWidget * QForce;
    QLabel * QLReferenceFrame;
    QLabel * QLTime; // time and valid using background color
};

// Widget with a component, can be used directly with cisstMultiTask component manager
class CISST_EXPORT prmForceCartesianGetQtWidgetComponent: public prmForceCartesianGetQtWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG);

public:
    prmForceCartesianGetQtWidgetComponent(const std::string & componentName, double periodInSeconds = 50.0 * cmn_ms);
    ~prmForceCartesianGetQtWidgetComponent() {}

    inline void Configure(const std::string & CMN_UNUSED(filename) = "") override {};
    void Startup(void) override;
    inline void Cleanup(void) override {};

private slots:
    void timerEvent(QTimerEvent * event) override;

private:
    int TimerPeriodInMilliseconds;
    static constexpr int PlotSamplePeriodInMilliseconds = 10;
    int DisplayTimerId = 0;
    int PlotTimerId = 0;
    mtsFunctionRead measured_cf;
    prmForceCartesianGet m_measured_cf;
};

CMN_DECLARE_SERVICES_INSTANTIATION(prmForceCartesianGetQtWidgetComponent);

#endif // _prmForceCartesianGetQtWidget_h
