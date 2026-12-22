// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-01-03
//
// Copyright (c) 2019-2023 Johns Hopkins University

#ifndef _prmInputDataQtWidget_h
#define _prmInputDataQtWidget_h

#include <QWidget>

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsComponent.h>
#include <cisstParameterTypes/prmInputData.h>
#include <EigenQt/Plot2DWidget.h>
#include <EigenQt/VectorWidget.h>

// Always include last
#include <cisstParameterTypes/prmExportQt.h>

class QSpinBox;

class CISST_EXPORT prmInputDataQtWidget: public QWidget
{
    Q_OBJECT;

public:
    prmInputDataQtWidget(const std::string & name = "prmInputDataQtWidget");
    ~prmInputDataQtWidget(void) {};

    inline void setupUi(void) {};

    /*! Set value, this method will update the values displayed in the
      Qt Widget. */
    void SetValue(const prmInputData & newValue);

private slots:
    void SlotPlotIndex(int newAxis);

protected:
    //! add the selected analog input to the plot history
    void SamplePlot(const prmInputData & newValue);

    EigenQt::VectorView * QVRAnalogInputsWidget;
    EigenQt::VectorView * QVRDigitalInputsWidget;

    EigenQt::Plot2DWidget * QVPlot;
    EigenQt::Plot2D::Signal * AnalogSignal;
    QSpinBox * QSBPlotIndex;
    int PlotIndex = 0;
    //! SetValue samples the plot unless a derived class does it separately
    bool PlotOnSetValue = true;
};

// Widget with a component, can be used directly with cisstMultiTask component manager
class CISST_EXPORT prmInputDataQtWidgetComponent: public prmInputDataQtWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG);

public:
    prmInputDataQtWidgetComponent(const std::string & componentName, double periodInSeconds = 50.0 * cmn_ms);
    ~prmInputDataQtWidgetComponent() {}

    inline void Configure(const std::string & CMN_UNUSED(filename) = "") override {};
    void Startup(void) override;
    inline void Cleanup(void) override {};

signals:
    void SignalInputDataEvent(prmInputData);
private slots:
    void timerEvent(QTimerEvent * event) override;
    void SlotInputDataEvent(prmInputData);
private:
    void InputDataEventHandler(const prmInputData & inputData);
    int TimerPeriodInMilliseconds;
    static constexpr int PlotSamplePeriodInMilliseconds = 10;
    int DisplayTimerId = 0;
    int PlotTimerId = 0;
    prmInputData mInputData;
};

Q_DECLARE_METATYPE(prmInputData);

CMN_DECLARE_SERVICES_INSTANTIATION(prmInputDataQtWidgetComponent);

#endif // _prmInputDataQtWidget_h
