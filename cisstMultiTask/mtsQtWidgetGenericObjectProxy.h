// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011-2023 Johns Hopkins University

#ifndef _mtsQtWidgetGenericObjectProxy_h
#define _mtsQtWidgetGenericObjectProxy_h

#include <cisstMultiTask/mtsQtWidgetGenericObject.h>

class QLabel;
class QSpinBox;
class QComboBox;
class QDoubleSpinBox;
class QLineEdit;
class QTableWidget;

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

// -- mtsInt
class CISST_EXPORT mtsQtWidgetIntRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QLabel * Label;
 public:
    mtsQtWidgetIntRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetIntRead);

class CISST_EXPORT mtsQtWidgetIntWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QSpinBox * SpinBox;
 public:
    mtsQtWidgetIntWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetIntWrite);


// -- mtsBool
class CISST_EXPORT mtsQtWidgetBoolRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QLabel * Label;
 public:
    mtsQtWidgetBoolRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetBoolRead);

class CISST_EXPORT mtsQtWidgetBoolWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QComboBox * ComboBox;
 public:
    mtsQtWidgetBoolWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetBoolWrite);


// -- mtsDouble
class CISST_EXPORT mtsQtWidgetDoubleRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QLabel * Label;
 public:
    mtsQtWidgetDoubleRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetDoubleRead);

class CISST_EXPORT mtsQtWidgetDoubleWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QDoubleSpinBox * DoubleSpinBox;
 public:
    mtsQtWidgetDoubleWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetDoubleWrite);


// -- mtsStdString
class CISST_EXPORT mtsQtWidgetStdStringRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QLabel * Label;
 public:
    mtsQtWidgetStdStringRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetStdStringRead);

class CISST_EXPORT mtsQtWidgetStdStringWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QLineEdit * LineEdit;
 public:
    mtsQtWidgetStdStringWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetStdStringWrite);


// -- mtsStateIndex
class CISST_EXPORT mtsQtWidgetStateIndexRead: public mtsQtWidgetGenericObjectRead
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QLabel * Label;
 public:
    mtsQtWidgetStateIndexRead(void);
    bool SetValue(const mtsGenericObject & value) override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetStateIndexRead);

class CISST_EXPORT mtsQtWidgetStateIndexWrite: public mtsQtWidgetGenericObjectWrite
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
 private:
    QTableWidget * TableWidget;
    QSpinBox * IndexSpinBox;
    QDoubleSpinBox * TicksSpinBox;
    QDoubleSpinBox * LengthSpinBox;
    static QWidget * MakeSpinBox();
    static QWidget * MakeDoubleSpinBox();
 public:
    mtsQtWidgetStateIndexWrite(void);
    bool SetValue(const mtsGenericObject & value) override;
    bool GetValue(mtsGenericObject & placeHolder) const override;
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtWidgetStateIndexWrite);

#endif // _mtsQtWidgetGenericObject_h
