// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-01-03
//
// Copyright (c) 2019-2026 Johns Hopkins University

#include <cisstParameterTypes/prmInputDataQtWidget.h>

#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include <cisstOSAbstraction/osaTimeServer.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>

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
    QVRDigitalInputsWidget = new vctQtWidgetDynamicVectorBoolRead();
    digitalLayout->addWidget(QVRDigitalInputsWidget);
    dataLayout->addLayout(digitalLayout);

    QHBoxLayout * analogLayout = new QHBoxLayout;
    QLabel * analogLabel = new QLabel("Analog Signals");
    analogLayout->addWidget(analogLabel);
    QVRAnalogInputsWidget = new vctQtWidgetDynamicVectorDoubleRead();
    analogLayout->addWidget(QVRAnalogInputsWidget);
    dataLayout->addLayout(analogLayout);

    // plot
    QVPlot = new vctPlot2DOpenGLQtWidget();
    vctPlot2DBase::Scale * scaleSignal = QVPlot->AddScale("signal");
    AnalogSignal = scaleSignal->AddSignal("analog");
    AnalogSignal->SetColor(vctDouble3(1.0, 0.0, 0.0));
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
    QVRAnalogInputsWidget->SetValue(newValue.AnalogInputs());
    QVRDigitalInputsWidget->SetValue(newValue.DigitalInputs());

    // check if analog signals are provided
    const int nbAnalogInputs = newValue.AnalogInputs().size();
    if (nbAnalogInputs > 0) {
        // check for new size
        if (nbAnalogInputs != (QSBPlotIndex->maximum() + 1)) {
            QSBPlotIndex->setMaximum(nbAnalogInputs - 1);
            QSBPlotIndex->setEnabled(true);
            PlotIndex = 0;
        }
        AnalogSignal->AppendPoint(vctDouble2(newValue.Timestamp(), newValue.AnalogInputs()[PlotIndex]));
        QVPlot->update();
    } else {
        QSBPlotIndex->setMaximum(-1);
        QSBPlotIndex->setEnabled(false);
    }
}

void prmInputDataQtWidget::SlotPlotIndex(int newAxis)
{
    PlotIndex = newAxis;
    QVPlot->SetContinuousExpandYResetSlot();
}

CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(prmInputDataQtWidgetComponent, mtsComponent, std::string);

prmInputDataQtWidgetComponent::prmInputDataQtWidgetComponent(const std::string & componentName, double periodInSeconds):
    prmInputDataQtWidget(componentName),
    mtsComponent(componentName),
    TimerPeriodInMilliseconds(periodInSeconds * 1000)
{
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
    startTimer(TimerPeriodInMilliseconds); // ms
}

void prmInputDataQtWidgetComponent::timerEvent(QTimerEvent * CMN_UNUSED(event))
{
    // make sure we should update the display
    if (this->isHidden()) {
        return;
    }
    // use local timestamp to prevent strange plotting in past if older data show up
    mInputData.Timestamp() = mtsComponentManager::GetInstance()->GetTimeServer().GetRelativeTime();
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
