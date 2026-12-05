// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-12-09
//
// Copyright (c) 2019-2024 Johns Hopkins University

#include <cisstCommon/cmnJointType.h>
#include <cisstParameterTypes/prmPositionJointSetQtWidget.h>
#include <cisstParameterTypes/prmConfigurationJoint.h>
#include <cisstParameterTypes/prmPositionJointSet.h>

#include <QHBoxLayout>
#include <QPushButton>

prmPositionJointSetQtWidget::prmPositionJointSetQtWidget(void):
    QWidget(),
    measured_js(0),
    configuration_js(0),
    move_jp(0),
    mPrismaticFactor(1.0),
    mRevoluteFactor(1.0),
    mNeedsConversion(false)
{
}

void prmPositionJointSetQtWidget::setupUi(void)
{
    QHBoxLayout * layout = new QHBoxLayout();
    layout->setContentsMargins(2, 2, 2, 2);
    this->setLayout(layout);

    QPBRead = new QPushButton("Read");
    layout->addWidget(QPBRead);
    QPBMove = new QPushButton("Move");
    QPBMove->setEnabled(false);
    layout->addWidget(QPBMove);

    QVWPosition = new EigenQt::VectorEditor(EigenQt::VectorEditor::SpinBox);
    QVWPosition->setPrecision(3);
    QVWPosition->setSizePolicy(QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed));
    layout->addWidget(QVWPosition);

    // connect buttons
    connect(QPBRead, SIGNAL(clicked()),
            this, SLOT(SlotRead()));
    connect(QPBMove, SIGNAL(clicked()),
            this, SLOT(SlotSetPositionGoalJoint()));
}

void prmPositionJointSetQtWidget::SlotRead(void)
{
    QPBMove->setEnabled(false);
    if (!measured_js) {
        return;
    }
    if (!configuration_js) {
        return;
    }
    prmStateJoint state;
    mtsExecutionResult executionResult = (*measured_js)(state);
    if (!executionResult) {
        return;
    }

    if (mNeedsConversion) {
        prmConfigurationJoint configuration;
        executionResult = (*configuration_js)(configuration);
        if (!executionResult) {
            return;
        }
        if (configuration.Type().size() == (size_t)state.Position().size()) {
            cmnJointTypeToFactor(configuration.Type(), mPrismaticFactor, mRevoluteFactor, mFactors);

            // temp vectors
            mTemp1.resize(state.Position().size());
            mTemp2.resize(state.Position().size());

            // set position first to resize vector widget
            mTemp1.fill(0.0);
            QVWPosition->setValue(mTemp1);

            // set range
            mTemp1.array() = mFactors.array().cwiseProduct(configuration.PositionMin());
            mTemp2.array() = mFactors.array().cwiseProduct(configuration.PositionMax());
            QVWPosition->setRange(mTemp1, mTemp2);

            // set position again but this time with actual values
            mTemp1.array() = mFactors.array().cwiseProduct(state.Position().array());
            QVWPosition->setValue(mTemp1);
            QPBMove->setEnabled(true);
        }
    } else {
        QVWPosition->setValue(state.Position());
        QPBMove->setEnabled(true);
    }
}

void prmPositionJointSetQtWidget::SlotSetPositionGoalJoint(void)
{
    if (!move_jp) {
        return;
    }
    // get the values from the widget
    mTemp1.resize(QVWPosition->columnCount());
    QVWPosition->readValues(mTemp1);
    // prepare goal with proper units
    prmPositionJointSet goal;
    goal.Goal().resize(mTemp1.size());
    if (mNeedsConversion) {
        goal.Goal().array() = mTemp1.array().cwiseQuotient(mFactors.array());
    } else {
        goal.Goal() = mTemp1;
    }
    (*move_jp)(goal);
}
