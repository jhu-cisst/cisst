// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ali Uneri, Peter Kazanzides
// Created on: 2009-10-22
//
// Copyright (c) 2009-2025 Johns Hopkins University

#ifndef _mainQtComponent_h
#define _mainQtComponent_h

#include <cisstMultiTask/mtsComponent.h>

#ifdef mtsExPeriodicTaskGuiQt_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif
#include <cisstCommon/cmnExportMacros.h>
#undef CISST_THIS_LIBRARY_AS_DLL

// Currently hard-coded, but could be added as constructor parameter
const unsigned int NumSineTasks = 2;

class QWidget;
class displayQtComponent;

class CISST_EXPORT mainQtComponent: public mtsComponent
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_LOD_RUN_ERROR);

    QWidget * mainWidget;
    displayQtComponent * display[NumSineTasks];

 public:

    mainQtComponent(const std::string & name);
    ~mainQtComponent();

    void Startup(void) override;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mainQtComponent);

#endif  // _mainQtComponent_h
