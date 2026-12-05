// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2017-03-22
//
// Copyright (c) 2017-2024 Johns Hopkins University

#include <cisstCommon/cmnJointType.h>
#include <cisstParameterTypes/prmStateJointQtWidget.h>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

prmStateJointQtWidget::prmStateJointQtWidget(void):
    QWidget(),
    mPrismaticFactor(1.0),
    mRevoluteFactor(1.0),
    mNeedsConversion(false)
{
    QVBoxLayout * layout = new QVBoxLayout();
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    this->setLayout(layout);

    int labelWidth;
    QSize size;

    QWPosition = new QWidget();
    QHBoxLayout * positionLayout = new QHBoxLayout();
    positionLayout->setContentsMargins(2, 2, 2, 2);
    QWPosition->setLayout(positionLayout);
    QLabel * positionLabel = new QLabel("Position");
    size = positionLabel->sizeHint();
    labelWidth = size.width();
    positionLayout->addWidget(positionLabel);
    QVRPosition = new EigenQt::VectorView();
    QVRPosition->setPrecision(3);
    positionLayout->addWidget(QVRPosition);
    layout->addWidget(QWPosition);

    QWVelocity = new QWidget();
    QHBoxLayout * velocityLayout = new QHBoxLayout();
    velocityLayout->setContentsMargins(2, 2, 2, 2);
    QWVelocity->setLayout(velocityLayout);
    QLabel * velocityLabel = new QLabel("Velocity");
    velocityLayout->addWidget(velocityLabel);
    size = velocityLabel->sizeHint();
    if (size.width() > labelWidth) {
        labelWidth = size.width();
    }
    QVRVelocity = new EigenQt::VectorView();
    QVRVelocity->setPrecision(3);
    velocityLayout->addWidget(QVRVelocity);
    layout->addWidget(QWVelocity);

    QWEffort = new QWidget();
    QHBoxLayout * effortLayout = new QHBoxLayout();
    effortLayout->setContentsMargins(2, 2, 2, 2);
    QWEffort->setLayout(effortLayout);
    QLabel * effortLabel = new QLabel("Effort");
    effortLayout->addWidget(effortLabel);
    size = effortLabel->sizeHint();
    if (size.width() > labelWidth) {
        labelWidth = size.width();
    }
    QVREffort = new EigenQt::VectorView();
    QVREffort->setPrecision(3);
    effortLayout->addWidget(QVREffort);
    layout->addWidget(QWEffort);

    this->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    positionLabel->setFixedWidth(labelWidth);
    velocityLabel->setFixedWidth(labelWidth);
    effortLabel->setFixedWidth(labelWidth);
}

void prmStateJointQtWidget::SetValue(const prmStateJoint & newValue)
{
    // -- position
    if (newValue.Position().size() != 0) {
        QWPosition->show();
        if (mNeedsConversion
            && (mConfiguration.Type().size() == (size_t)newValue.Position().size())) {
            // update scaling factors if needed based on vector size
            if (newValue.Position().size() != mPositionFactors.size()) {
                if (mConfiguration.Type().size() != 0) {
                    cmnJointTypeToFactor(mConfiguration.Type(), mPrismaticFactor, mRevoluteFactor, mPositionFactors);
                }
            }
            mTempVector.resize(newValue.Position().size());
            mTempVector.array() = mPositionFactors.array().cwiseProduct(newValue.Position().array());
            QVRPosition->setValue(mTempVector);
        } else {
            QVRPosition->setValue(newValue.Position());
        }
    } else {
        QWPosition->hide();
    }

    // -- velocity
    if (newValue.Velocity().size() != 0) {
        QWVelocity->show();
        if (mNeedsConversion
            && (mConfiguration.Type().size() == (size_t)newValue.Velocity().size())) {
            // update scaling factors if needed based on vector size
            if (newValue.Velocity().size() != mVelocityFactors.size()) {
                if (mConfiguration.Type().size() != 0) {
                    cmnJointTypeToFactor(mConfiguration.Type(), mPrismaticFactor, mRevoluteFactor, mVelocityFactors);
                }
            }
            mTempVector.resize(newValue.Velocity().size());
            mTempVector.array() = mVelocityFactors.array().cwiseProduct(newValue.Velocity().array());
            QVRVelocity->setValue(mTempVector);
        } else {
            QVRVelocity->setValue(newValue.Velocity());
        }
    } else {
        QWVelocity->hide();
    }

    // -- effort
    if (newValue.Effort().size() != 0) {
        QWEffort->show();
        QVREffort->setValue(newValue.Effort());
    } else {
        QWEffort->hide();
    }
}
