// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2017-12-12
//
// Copyright (c) 2017 Johns Hopkins University

#ifndef _prmPositionCartesianGetQtWidget_h
#define _prmPositionCartesianGetQtWidget_h

#include <QWidget>
#include <cisstVector/vctQtWidgetFrame.h>
#include <cisstParameterTypes/prmPositionCartesianGet.h>

// Always include last
#include <cisstParameterTypes/prmExportQt.h>

class QLabel;

class CISST_EXPORT prmPositionCartesianGetQtWidget: public QWidget
{
    Q_OBJECT;

public:
    prmPositionCartesianGetQtWidget(void);
    ~prmPositionCartesianGetQtWidget(void) {};

    inline void setupUi(void) {};

    /*! Set value, this method will update the values display in the
      Qt Widget for position, velocity and effort. */
    void SetValue(const prmPositionCartesianGet & newValue);

    inline void SetPrismaticRevoluteFactors(const double & prismatic, const double & revolute) {
        QFPosition->SetPrismaticRevoluteFactors(prismatic, revolute);
    }

protected:
    vctQtWidgetFrameDoubleRead * QFPosition;
    QLabel * QLReferenceFrame;
    QLabel * QLTime; // time and valid using background color
};

#endif // _prmPositionCartesianGetQtWidget_h
