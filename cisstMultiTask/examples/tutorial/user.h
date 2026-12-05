// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-05-14
//
// Copyright (c) 2014 Johns Hopkins University

#ifndef _user_h
#define _user_h

#include <cisstMultiTask/mtsTaskContinuous.h>

class user: public mtsTaskContinuous {
    // used to control the log level, "Run Error" by default
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

 protected:
    void SetupInterfaces(void);
    void PrintUsage(void) const;

    // [doc-required-functions-start]
    // functions used in the interface required to send commands to counter
    mtsFunctionVoid Reset;
    mtsFunctionRead GetValue;
    mtsFunctionWrite SetIncrement;
    // [doc-required-functions-end]

    // [doc-event-handlers-start]
    // methods used as event handlers for events coming from counter
    void OverflowHandler(void);
    void InvalidIncrementHandler(const std::string & message);
    // [doc-event-handlers-end]

 public:
    bool Quit;

    // provide a name for the task.  Also used to populate the
    // interface(s)
    user(const std::string & componentName);
    ~user() {};

    // all four methods are pure virtual in mtsTask
    void Configure(const std::string & CMN_UNUSED(filename)) override {};
    void Startup(void) override;    // set some initial values
    void Run(void) override;        // performed over and over
    void Cleanup(void) override {}; // user defined cleanup
};

CMN_DECLARE_SERVICES_INSTANTIATION(user);

#endif // _user_h
