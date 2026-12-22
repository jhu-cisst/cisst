// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2017-12-12
//
// Copyright (c) 2017-2022 Johns Hopkins University

#include <cisstParameterTypes/prmForceCartesianGetQtWidget.h>

#include <EigenQt/WrenchWidget.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTime>
#include <QTimerEvent>

prmForceCartesianGetQtWidget::prmForceCartesianGetQtWidget(void):
    QWidget()
{
    QVBoxLayout * layout = new QVBoxLayout();
    layout->setSpacing(0);
    layout->setContentsMargins(2, 2, 2, 2);
    this->setLayout(layout);

    QHBoxLayout * topLayout = new QHBoxLayout();
    topLayout->setSpacing(0);
    topLayout->setContentsMargins(1, 0, 0, 0);
    layout->addLayout(topLayout);

    QLReferenceFrame = new QLabel("Name");
    topLayout->addWidget(QLReferenceFrame);

    topLayout->addStretch();

    QLTime = new QLabel("Time");
    QLTime->setStyleSheet("QLabel { background-color: rgb(255, 100, 100) }");
    topLayout->addWidget(QLTime);

    QForce = new EigenQt::WrenchWidget(EigenQt::WrenchWidget::Plot2D);
    layout->addWidget(QForce);
}

void prmForceCartesianGetQtWidget::SetValue(const prmForceCartesianGet & newValue)
{
    // reference frame
    if (!newValue.MovingFrame().empty()) {
        std::string referenceFrame = newValue.MovingFrame();
        if (!newValue.ReferenceFrame().empty()) {
            referenceFrame.append("/");
            referenceFrame.append(newValue.ReferenceFrame());
        }
        QLReferenceFrame->setText(referenceFrame.c_str());
        QLReferenceFrame->show();
    } else {
        QLReferenceFrame->hide();
    }
    // position
    QForce->setValue(newValue.F(), newValue.T(), newValue.Timestamp());
    // timestamp & valid
    QTime time(0, 0);
    QLTime->setText(time.addSecs(static_cast<int>(newValue.Timestamp())).toString("hh:mm:ss"));
    if (newValue.Valid()) {
        QLTime->setStyleSheet("QLabel { background-color: rgb(50, 255, 50) }");
    } else {
        QLTime->setStyleSheet("QLabel { background-color: rgb(255, 100, 100) }");
    }
}


CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(prmForceCartesianGetQtWidgetComponent, mtsComponent, std::string);

prmForceCartesianGetQtWidgetComponent::prmForceCartesianGetQtWidgetComponent(const std::string & componentName, double periodInSeconds):
    mtsComponent(componentName),
    TimerPeriodInMilliseconds(periodInSeconds * 1000)
{
    // Setup CISST Interface
    mtsInterfaceRequired * interfaceRequired = AddInterfaceRequired("Component");
    if (interfaceRequired) {
        interfaceRequired->AddFunction("measured_cf", measured_cf);
    }
}

void prmForceCartesianGetQtWidgetComponent::Startup(void)
{
    DisplayTimerId = startTimer(TimerPeriodInMilliseconds); // ms
    PlotTimerId = startTimer(PlotSamplePeriodInMilliseconds, Qt::PreciseTimer);
}

void prmForceCartesianGetQtWidgetComponent::timerEvent(QTimerEvent * event)
{
    // make sure we should update the display
    if (this->isHidden()) {
        return;
    }

    measured_cf(m_measured_cf);
    if (event->timerId() == PlotTimerId) {
        QForce->addPlotSample(m_measured_cf.F(), m_measured_cf.T(), m_measured_cf.Timestamp());
        return;
    }
    prmForceCartesianGetQtWidget::SetValue(m_measured_cf);
}
