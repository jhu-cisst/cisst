// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include "prmForceCartesianGetTest.h"
#include "prmTestGenericObjectConstructor.h"

#include <cisstParameterTypes/prmForceCartesianGet.h>
#include <Eigen/Geometry>


void prmForceCartesianGetTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmForceCartesianGet force;
    prmTestGenericObjectConstructor(force);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(force);
    force.Force() = Eigen::Vector<double, 6>::Random() * 10.0;
    prmForceCartesianGet forceCopy(force);
    prmTestGenericObjectCopyConstructor(force, forceCopy);
    CPPUNIT_ASSERT(force.Force() == forceCopy.Force());
}
