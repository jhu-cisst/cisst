// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2011 Johns Hopkins University

#include "clockComponent.h"

#include <cisstCommon/cmnConstants.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>

CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(clockComponent, mtsComponent, std::string);

clockComponent::clockComponent(const std::string & componentName):
    mtsComponent(componentName)
{
    SetupInterfaces();
}

void clockComponent::SetupInterfaces(void)
{
    mtsInterfaceProvided * interfaceProvided;
    interfaceProvided = AddInterfaceProvided("MainInterface");
    if (!interfaceProvided) {
        CMN_LOG_CLASS_INIT_ERROR << "failed to add \"MainInterface\" to component \"" << this->GetName() << "\"" << std::endl;
    }
    if (!interfaceProvided->AddCommandRead(&clockComponent::GetTime, this, "GetTime")) {
        CMN_LOG_CLASS_INIT_ERROR << "failed to add command to interface\"" << interfaceProvided->GetFullName() << "\"" << std::endl;
    }
    Timer.Reset(); // reset the clock
    Timer.Start(); // start the clock
}

void clockComponent::GetTime(mtsDouble & time) const
{
    time = durationToSeconds(Timer.GetElapsedTime()); // get the time since started
}
