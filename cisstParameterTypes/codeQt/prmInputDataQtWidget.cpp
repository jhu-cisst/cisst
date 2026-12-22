// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-01-03
//
// Copyright (c) 2019-2026 Johns Hopkins University

#include <cisstParameterTypes/prmInputDataQtWidget.h>

#include <chrono>
#include <QSpinBox>
#include <QTimerEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstOSAbstraction/osaTime.h>


prmInputDataQtWidget::prmInputDataQtWidget(const std::string & name):
    QWidget()
{
    this->setObjectName(name.c_str());

    QVBoxLayout * dataLayout = new QVBoxLayout;
    this->setLayout(dataLayout);

    // text display
    QHBoxLayout * digitalLayout = new QHBoxLayout;
    QLabel * digitalLabel = new QLabel("Digital Signals");
    digitalLayout->addWidget(digitalLabel);
    QVRDigitalInputsWidget = new EigenQt::VectorView();
    digitalLayout->addWidget(QVRDigitalInputsWidget);
    dataLayout->addLayout(digitalLayout);

    QHBoxLayout * analogLayout = new QHBoxLayout;
    QLabel * analogLabel = new QLabel("Analog Signals");
    analogLayout->addWidget(analogLabel);
    QVRAnalogInputsWidget = new EigenQt::VectorView();
    analogLayout->addWidget(QVRAnalogInputsWidget);
    dataLayout->addLayout(analogLayout);

    // plot
    QVPlot = new EigenQt::Plot2DWidget();
    // One minute of history at 100 Hz, showing the latest ten seconds.
    QVPlot->setHistoryDuration(60.0, 100.0);
    QVPlot->setLiveWindowDuration(10.0);
    EigenQt::Plot2D::Scale * scaleSignal = QVPlot->addScale("signal");
    AnalogSignal = scaleSignal->addSignal("analog");
    AnalogSignal->setColor(Eigen::Vector3d(1.0, 0.0, 0.0));
    QVPlot->setSizePolicy(QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding));
    dataLayout->addWidget(QVPlot);

    QSBPlotIndex = new QSpinBox();
    QSBPlotIndex->setRange(0, -1);
    QSBPlotIndex->setEnabled(false);
    dataLayout->addWidget(QSBPlotIndex);

    connect(QSBPlotIndex, SIGNAL(valueChanged(int)), this, SLOT(SlotPlotIndex(int)));
}

void prmInputDataQtWidget::SetValue(const prmInputData & newValue)
{
    // update text display
    QVRAnalogInputsWidget->setValue(newValue.AnalogInputs());
    QVRDigitalInputsWidget->setValue(newValue.DigitalInputs());

    // check if analog signals are provided
    const int nbAnalogInputs = newValue.AnalogInputs().size();
    if (nbAnalogInputs > 0) {
        // check for new size
        if (nbAnalogInputs != (QSBPlotIndex->maximum() + 1)) {
            QSBPlotIndex->setMaximum(nbAnalogInputs - 1);
            QSBPlotIndex->setEnabled(true);
            PlotIndex = 0;
        }
        if (PlotOnSetValue) {
            SamplePlot(newValue);
        }
        QVPlot->update();
    } else {
        QSBPlotIndex->setMaximum(-1);
        QSBPlotIndex->setEnabled(false);
    }
}

void prmInputDataQtWidget::SamplePlot(const prmInputData & newValue)
{
    if ((PlotIndex >= 0) && (static_cast<size_t>(PlotIndex) < static_cast<size_t>(newValue.AnalogInputs().size()))) {
        AnalogSignal->appendPoint(Eigen::Vector2d(newValue.Timestamp(), newValue.AnalogInputs()[PlotIndex]));
    }
}

void prmInputDataQtWidget::SlotPlotIndex(int newAxis)
{
    PlotIndex = newAxis;
    QVPlot->setContinuousExpandYResetSlot();
}

CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(prmInputDataQtWidgetComponent, mtsComponent, std::string);

prmInputDataQtWidgetComponent::prmInputDataQtWidgetComponent(const std::string & componentName, double periodInSeconds):
    prmInputDataQtWidget(componentName),
    mtsComponent(componentName),
    TimerPeriodInMilliseconds(periodInSeconds * 1000)
{
    // the plot is sampled by its own timer
    PlotOnSetValue = false;
    // Setup CISST Interface
    mtsInterfaceRequired * interfaceRequired = AddInterfaceRequired("Component");
    if (interfaceRequired) {
        interfaceRequired->AddEventHandlerWrite(&prmInputDataQtWidgetComponent::InputDataEventHandler,
                                                this, "input_data");
    }
    setupUi();
    qRegisterMetaType<prmInputData>();
    connect(this, SIGNAL(SignalInputDataEvent(prmInputData)),
            this, SLOT(SlotInputDataEvent(prmInputData)));
}

void prmInputDataQtWidgetComponent::Startup(void)
{
    DisplayTimerId = startTimer(TimerPeriodInMilliseconds); // ms
    PlotTimerId = startTimer(PlotSamplePeriodInMilliseconds, Qt::PreciseTimer);
}

void prmInputDataQtWidgetComponent::timerEvent(QTimerEvent * event)
{
    // make sure we should update the display
    if (this->isHidden()) {
        return;
    }
    // use local timestamp to prevent strange plotting in past if older data show up
    mInputData.Timestamp() = durationToSeconds(std::chrono::steady_clock::now().time_since_epoch());
    if (event->timerId() == PlotTimerId) {
        SamplePlot(mInputData);
        return;
    }
    SetValue(mInputData);
}

void prmInputDataQtWidgetComponent::SlotInputDataEvent(prmInputData inputData)
{
    mInputData = inputData;
}

void prmInputDataQtWidgetComponent::InputDataEventHandler(const prmInputData & inputData)
{
    emit SignalInputDataEvent(inputData);
}
