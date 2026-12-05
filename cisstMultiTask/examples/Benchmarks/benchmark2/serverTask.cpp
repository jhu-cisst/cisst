// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-09-09
//
// Copyright (c) 2009 Johns Hopkins University

#include <cisstCommon/cmnConstants.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>

#include "serverTask.h"
#include "configuration.h"

// required to implement the class services, see cisstCommon
CMN_IMPLEMENT_SERVICES(serverTask);

unsigned int NumberOfSamplesCollected;

serverTask::serverTask(const std::string & taskName, double period):
    mtsTaskPeriodic(taskName, period, false, 5000)
{
    NumberOfSamplesCollected = 0;

    mtsInterfaceProvided * providedInterface = AddInterfaceProvided("Provided");
    if (providedInterface) {
        providedInterface->AddCommandQualifiedRead(&serverTask::QualifiedRead, this, "QualifiedRead");
    }
}

void serverTask::QualifiedRead(const mtsDouble & tic, mtsDouble & toc) const
{
    toc = tic;

    ++NumberOfSamplesCollected;
}

void serverTask::Startup(void)
{}

void serverTask::Run(void)
{}

bool serverTask::IsBenchmarkCompleted(void) const
{
    return (NumberOfSamplesCollected >= confNumberOfSamples);
}
