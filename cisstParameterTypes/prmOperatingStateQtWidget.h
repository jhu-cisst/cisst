// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-01-15
//
// Copyright (c) 2019 Johns Hopkins University

#ifndef _prmOperatingStateQtWidget_h
#define _prmOperatingStateQtWidget_h

#include <QWidget>
#include <QMetaType>

#include <cisstMultiTask/mtsFunctionWrite.h>
#include <cisstParameterTypes/prmOperatingState.h>

// Always include last
#include <cisstParameterTypes/prmExportQt.h>

// so we can have slots/signals with prmOperatingState
Q_DECLARE_METATYPE(prmOperatingState);

class QLabel;

class CISST_EXPORT prmOperatingStateQtWidget: public QWidget
{
    Q_OBJECT;

public:
    prmOperatingStateQtWidget(void);
    ~prmOperatingStateQtWidget(void) {};

    void setupUi(void);

    void setEnabled(bool enable);

    void SetInterfaceRequired(mtsInterfaceRequired * interfaceRequired);

    /*! Set value, this method will update the values display in the
      Qt Widget. */
    void SetValue(const prmOperatingState & newValue);

 signals:
    void SignalOperatingState(const prmOperatingState & state);

 private slots:
    void ShowContextMenu(const QPoint & pos);
    void SlotOperatingStateEventHandler(const prmOperatingState & state);

protected:
    void OperatingStateEventHandler(const prmOperatingState & state);

    QLabel * QLState;
    QLabel * QLTime; // time and valid using background color
    QLabel * QLIsHomed;
    QLabel * QLIsBusy;

    mtsFunctionWrite mStateCommand;
    bool mEnabled = true;
};

#endif // _prmOperatingStateQtWidget_h
