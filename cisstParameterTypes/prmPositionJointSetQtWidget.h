// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-12-09
//
// Copyright (c) 2019 Johns Hopkins University

#ifndef _prmPositionJointSetQtWidget_h
#define _prmPositionJointSetQtWidget_h

#include <QPushButton>

#include <cisstVector/vctQtWidgetDynamicVector.h>
#include <cisstMultiTask/mtsComponent.h>
#include <cisstParameterTypes/prmStateJoint.h>

// Always include last
#include <cisstParameterTypes/prmExportQt.h>

class CISST_EXPORT prmPositionJointSetQtWidget: public QWidget
{
    Q_OBJECT;

public:
    prmPositionJointSetQtWidget(void);
    ~prmPositionJointSetQtWidget(void) {};

    void setupUi(void);

    inline void SetPrismaticRevoluteFactors(const double & prismatic, const double & revolute) {
        mPrismaticFactor = prismatic;
        mRevoluteFactor = revolute;
        if ((prismatic == 1.0) && (revolute == 1.0)) {
            mNeedsConversion = false;
        } else {
            mNeedsConversion = true;
        }
    }

    inline void Read(void) {
        SlotRead();
    }

    mtsFunctionRead * measured_js;
    mtsFunctionRead * configuration_js;
    mtsFunctionWrite * move_jp;

protected:
    vctQtWidgetDynamicVectorDoubleWrite * QVWPosition;
    QPushButton * QPBRead;
    QPushButton * QPBMove;

    double mPrismaticFactor, mRevoluteFactor;
    bool mNeedsConversion;
    vctDoubleVec mFactors, mTemp1, mTemp2;

 private slots:
    void SlotRead(void);
    void SlotSetPositionGoalJoint(void);
};

#endif // _prmPositionJointSetQtWidget_h
