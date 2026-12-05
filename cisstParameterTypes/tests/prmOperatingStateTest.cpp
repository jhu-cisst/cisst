// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-03-18
//
// Copyright (c) 2019 Johns Hopkins University

// to make sure the enum values in prmOperatingState don't confict
// with Windows compilers #define and keywords
#include <cisstCommon/cmnPortability.h>
#if (CISST_OS == CISST_WINDOWS)
#include <windows.h>
#endif


#include "prmOperatingStateTest.h"
#include "prmTestGenericObjectConstructor.h"

#include <cisstParameterTypes/prmOperatingState.h>

void prmOperatingStateTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmOperatingState operatingState;
    prmTestGenericObjectConstructor(operatingState);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(operatingState);
    operatingState.State() = prmOperatingState::ENABLED;
    prmOperatingState operatingStateCopy(operatingState);
    prmTestGenericObjectCopyConstructor(operatingState, operatingStateCopy);
    CPPUNIT_ASSERT(operatingState.State() == operatingStateCopy.State());
}
