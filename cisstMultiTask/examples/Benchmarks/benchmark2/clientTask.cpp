// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-09-09
//
// Copyright (c) 2009-2019 Johns Hopkins University

#include "clientTask.h"
#include "configuration.h"

#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>

CMN_IMPLEMENT_SERVICES(clientTask);

clientTask::clientTask(const std::string & taskName, double period):
    mtsTaskPeriodic(taskName, period, false, 5000),
    NumberOfSamplesSkipped(0),
	NumberOfSamplesCollected(0),
    BenchmarkCompleted(false)
{
    // to communicate with the interface of the resource
    mtsInterfaceRequired * requiredInterface = AddInterfaceRequired("Required");
    if (requiredInterface) {
        requiredInterface->AddFunction("QualifiedRead", QualifiedReadFunction);
    }

	// Reserve memory space for results
    Results = Eigen::VectorXd::Zero(confNumberOfSamples);
}


void clientTask::Configure(const std::string & CMN_UNUSED(filename))
{}


void clientTask::Startup(void)
{}

void clientTask::Run(void)
{
    if (BenchmarkCompleted) return;

    // Skip some samples at start-up.
    if (NumberOfSamplesSkipped++ <= confNumberOfSamplesToSkip) return;

	// Placeholders to send and receive time information.
	mtsDouble currentTic, previousTic;

	// Keep the current relative time.
	currentTic.Data = durationToSeconds(std::chrono::steady_clock::now().time_since_epoch());

	// Execute the qualified read command across a network.
	QualifiedReadFunction(currentTic, previousTic);

    // Obtain the elapsed time and keep it.
	const double elapsedTime = durationToSeconds(std::chrono::steady_clock::now().time_since_epoch()) - previousTic;
    Results(NumberOfSamplesCollected++) = elapsedTime;

	if (NumberOfSamplesCollected == confNumberOfSamples) {        
        ShowResults();
        BenchmarkCompleted = true;
    } else {
        if (NumberOfSamplesCollected % (confNumberOfSamples / 20) == 0) {
            std::cout << ".";
        }
    }
}

bool clientTask::IsBenchmarkCompleted(void) const
{
    return BenchmarkCompleted;
}

void clientTask::ShowResults()
{
    double average = Results.sum() / Results.size();
    double min = Results.minCoeff();
    double max = Results.maxCoeff();

    std::cout << std::endl << std::endl
              << "--------------------------------------------------------------------" << std::endl
              << "Size of elements used (in bytes) : " << sizeof(mtsDouble) << std::endl
              << "Number of samples: " << NumberOfSamplesCollected << std::endl
              << "avg (ms) : " << cmnInternalTo_ms(average) << std::endl
              << "std (ms) : " << cmnInternalTo_ms(StandardDeviation(Results)) << std::endl
              << "min (ms) : " << cmnInternalTo_ms(min) << std::endl
              << "max (ms) : " << cmnInternalTo_ms(max) << std::endl;
}
