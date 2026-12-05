// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-07-21
//
// Copyright (c) 2014-2023 Johns Hopkins University

#ifndef _prmPositionCartesianArrayGetQtWidget_h
#define _prmPositionCartesianArrayGetQtWidget_h

#include <cisstCommon/cmnUnits.h>
#include <cisstVector/vctForwardDeclarationsQt.h>
#include <cisstMultiTask/mtsComponent.h>

#include <QWidget>

// Always include last
#include <cisstParameterTypes/prmExportQt.h>

class CISST_EXPORT prmPositionCartesianArrayGetQtWidget : public QWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

 public:
    prmPositionCartesianArrayGetQtWidget(const std::string & componentName, double periodInSeconds = 50.0 * cmn_ms);
    ~prmPositionCartesianArrayGetQtWidget() {}

    void Configure(const std::string & filename = "") override;
    void Startup(void) override;
    void Cleanup(void) override;

 protected:
    virtual void closeEvent(QCloseEvent * event) override;

 private slots:
    void timerEvent(QTimerEvent * event) override;

 private:
    //! setup GUI
    void setupUi(void);
    int TimerPeriodInMilliseconds;

 protected:
    struct ControllerStruct {
        mtsFunctionRead measured_cp_array;
    } Controller;

 private:
    vctPose3DQtWidget * QVPoses;
};

CMN_DECLARE_SERVICES_INSTANTIATION(prmPositionCartesianArrayGetQtWidget);

#endif // _prmPositionCartesianArrayGetQtWidget_h
