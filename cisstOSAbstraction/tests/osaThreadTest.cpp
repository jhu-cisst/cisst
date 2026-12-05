// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-10-24
//
// Copyright (c) 2007-2007 Johns Hopkins University

#include <cisstCommon/cmnPortability.h>

#include "osaThreadTest.h"

#include <string.h>

void osaThreadTest::TestThreadInternalsSize(void) {
    CPPUNIT_ASSERT(osaThread::INTERNALS_SIZE >= osaThread::SizeOfInternals());
}


void osaThreadTest::TestThreadIdInternalsSize(void) {
    CPPUNIT_ASSERT(osaThreadId::INTERNALS_SIZE >= osaThreadId::SizeOfInternals());
}


CPPUNIT_TEST_SUITE_REGISTRATION(osaThreadTest);


