// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011-2023 Johns Hopkins University

#ifndef _mtsQtWidgetVectorTypes_h
#define _mtsQtWidgetVectorTypes_h

#include <cisstMultiTask/mtsQtWidgetGenericObject.h>
#include <cisstVector/vctQtWidgetDynamicVector.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

// -- mtsDoubleVec
class CISST_EXPORT mtsQtWidgetDoubleVecRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    vctQtWidgetDynamicVectorDoubleRead * VectorWidget;
 public:
    mtsQtWidgetDoubleVecRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetDoubleVecRead);

class CISST_EXPORT mtsQtWidgetDoubleVecWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    vctQtWidgetDynamicVectorDoubleWrite * VectorWidget;
 public:
    mtsQtWidgetDoubleVecWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetDoubleVecWrite);


// -- mtsBoolVec
class CISST_EXPORT mtsQtWidgetBoolVecRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    vctQtWidgetDynamicVectorBoolRead * VectorWidget;
 public:
    mtsQtWidgetBoolVecRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetBoolVecRead);

class CISST_EXPORT mtsQtWidgetBoolVecWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    vctQtWidgetDynamicVectorBoolWrite * VectorWidget;
 public:
    mtsQtWidgetBoolVecWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetBoolVecWrite);

#endif // _mtsQtWidgetVectorTypes_h
