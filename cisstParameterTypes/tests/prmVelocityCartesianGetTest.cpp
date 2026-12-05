// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include "prmVelocityCartesianGetTest.h"
#include "prmTestGenericObjectConstructor.h"

#include <cisstParameterTypes/prmVelocityCartesianGet.h>


void prmVelocityCartesianGetTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmVelocityCartesianGet velocity;
    prmTestGenericObjectConstructor(velocity);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(velocity);
    velocity.VelocityLinear() = Eigen::Vector3d::Random() * 10.0;
    velocity.VelocityAngular() = Eigen::Vector3d::Random() * 10.0;
    prmVelocityCartesianGet velocityCopy(velocity);
    prmTestGenericObjectCopyConstructor(velocity, velocityCopy);
    CPPUNIT_ASSERT(velocity.VelocityLinear() == velocityCopy.VelocityLinear());
    CPPUNIT_ASSERT(velocity.VelocityAngular() == velocityCopy.VelocityAngular());
}
