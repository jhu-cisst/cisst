// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2012-06-26
//
// Copyright (c) 2012-2023 Johns Hopkins University

#ifndef _mtsQtApplication_h
#define _mtsQtApplication_h

#include <cisstMultiTask/mtsGenericObject.h>
#include <cisstMultiTask/mtsTaskContinuous.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

class QApplication;
class QBasicTimer;
class BasicTimerHandler;

/*!
  \file
  \brief Declaration of mtsQtApplication
*/


/*!
  \ingroup cisstMultiTaskQt

  mtsQtApplication provides a component wrapper for the single
  QApplication object that must be created when using the Qt toolkit.
  This component is derived from mtsTaskContinuous, and is set up
  to use the current (main) thread.
  The QApplication object is dynamically created in the class
  constructor, and the Run method calls QApplication::Exec, which
  does not return.

*/

class CISST_EXPORT mtsQtApplicationConstructorArg : public mtsGenericObject
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

    std::string Name;
    std::vector<std::string> Args;   // argc, argv

public:
    mtsQtApplicationConstructorArg();
    mtsQtApplicationConstructorArg(const std::string &name, int argc, char **argv);
    mtsQtApplicationConstructorArg(const mtsQtApplicationConstructorArg &other);
    virtual ~mtsQtApplicationConstructorArg();

    std::string GetName() const { return Name; }
    int GetArgc() const { return Args.size(); }
    void GetArgv(char ***argvp) const;

    void SerializeBinary(std::ostream & outputStream) const override;
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override;

    std::string HumanReadable(void) const override;

    /*! Delimited text output */
    void SerializeText(std::ostream & output, char delimiter = ',') const override;
    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override;
    void DeSerializeText(std::istream & input, char delimiter = ',') override;

};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtApplicationConstructorArg);

class CISST_EXPORT mtsQtApplication: public mtsTaskContinuous
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_ALL)

    QApplication * QtApp;   // Could also use global variable qApp
    int ArgcCopy;
    char **ArgvCopy;
    QBasicTimer * Timer;
    BasicTimerHandler * TimerHandler;

public:
    mtsQtApplication(const std::string &name, int &argc, char **argv);
    mtsQtApplication(const mtsQtApplicationConstructorArg &arg);
    virtual ~mtsQtApplication();

    void Startup(void) override;
    void Run(void) override;
    void Process(void);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsQtApplication);

#endif  // _mtsQtApplication_h
