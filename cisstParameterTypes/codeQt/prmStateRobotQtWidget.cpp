// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2017-03-22
//
// Copyright (c) 2017-2019 Johns Hopkins University

#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstParameterTypes/prmStateRobotQtWidget.h>

#include <QVBoxLayout>

prmStateRobotQtWidget::prmStateRobotQtWidget(void):
    QWidget()
{
    QSJWidget = new prmStateJointQtWidget();
    QPCGWidget = new prmPositionCartesianGetQtWidget();
}

void prmStateRobotQtWidget::SetPrismaticRevoluteFactors(const double & prismatic, const double & revolute)
{
    QSJWidget->SetPrismaticRevoluteFactors(prismatic, revolute);
    QPCGWidget->SetPrismaticRevoluteFactors(prismatic, revolute);
}

void prmStateRobotQtWidget::setupUi(void)
{
    QVBoxLayout * layout = new QVBoxLayout;
    this->setLayout(layout);
    layout->addWidget(QSJWidget);
    layout->addWidget(QPCGWidget);
    QSJWidget->setupUi();
}



CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(prmStateRobotQtWidgetComponent, mtsComponent, std::string);

prmStateRobotQtWidgetComponent::prmStateRobotQtWidgetComponent(const std::string & componentName, double periodInSeconds):
    mtsComponent(componentName),
    TimerPeriodInMilliseconds(periodInSeconds * 1000)
{
    // Setup CISST Interface
    mtsInterfaceRequired * interfaceRequired = AddInterfaceRequired("Component");
    if (interfaceRequired) {
        interfaceRequired->AddFunction("configuration_js", configuration_js);
        interfaceRequired->AddFunction("measured_js", measured_js);
        interfaceRequired->AddFunction("measured_cp", measured_cp);
    }
    setupUi();
}

void prmStateRobotQtWidgetComponent::Startup(void)
{
    startTimer(TimerPeriodInMilliseconds); // ms
}

void prmStateRobotQtWidgetComponent::timerEvent(QTimerEvent * CMN_UNUSED(event))
{
    // make sure we should update the display
    if (this->isHidden()) {
        return;
    }

    // see if we should try to get configuration
    if ((ConfigurationJoint.Name().size() != StateJoint.Name().size())
        && (configuration_js.IsValid())) {
        configuration_js(ConfigurationJoint);
        QSJWidget->SetConfiguration(ConfigurationJoint);
    }
    measured_js(StateJoint);
    QSJWidget->SetValue(StateJoint);
    measured_cp(Position);
    QPCGWidget->SetValue(Position);
}
