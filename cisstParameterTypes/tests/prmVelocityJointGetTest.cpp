// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include "prmVelocityJointGetTest.h"
#include "prmTestGenericObjectConstructor.h"

#include <cisstParameterTypes/prmVelocityJointGet.h>


void prmVelocityJointGetTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmVelocityJointGet velocity(8);
    prmTestGenericObjectConstructor(velocity);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(velocity);
    velocity.Velocity() = Eigen::VectorXd::Random(velocity.Velocity().size()) * 10.0;;
    prmVelocityJointGet velocityCopy(velocity);
    prmTestGenericObjectCopyConstructor(velocity, velocityCopy);
    CPPUNIT_ASSERT(velocity.Velocity() == velocityCopy.Velocity());
}
