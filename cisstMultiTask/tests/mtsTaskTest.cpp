// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-03-05
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsStateTable.h>

#include "mtsTaskTest.h"

#include <string>

CMN_IMPLEMENT_SERVICES(mtsTaskTestTask);

mtsTaskTestTask::mtsTaskTestTask(const std::string & name, 
                                 double period) :
	mtsTaskPeriodic(name, period, false, 50)
{
}

void mtsTaskTestTask::TestGetStateVectorID(void)
{
    mtsDouble data1, data2;
	const size_t default_column_count = StateTable.GetNumberOfElements();
    CPPUNIT_ASSERT_EQUAL(default_column_count, static_cast<size_t>(4));
	const size_t user_column_count = 2;	// Data1, Data2
	const size_t total_column_count = default_column_count + user_column_count;
    StateTable.AddData(data1, "Data1");
    StateTable.AddData(data2, "Data2");
	CPPUNIT_ASSERT(total_column_count == StateTable.GetNumberOfElements());
}

void mtsTaskTest::TestGetStateVectorID(void)
{
    mtsTaskTestTask task("testingTask", 10 * cmn_ms);
    task.TestGetStateVectorID();
}

CPPUNIT_TEST_SUITE_REGISTRATION(mtsTaskTest);
