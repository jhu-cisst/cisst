// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides
// Created on: 2004-04-30
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cisstMultiTask/mtsInterfaceOutput.h>


mtsInterfaceOutput::mtsInterfaceOutput(const std::string & name, mtsComponent * component):
    mtsInterface(name, component)
{
}
