// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include "prmVelocityCartesianGetTest.h"
#include "prmTestGenericObjectConstructor.h"
#include "prmSetAndTestGenericObjectSerialization.h"

#include <cisstVector/vctRandom.h>
#include <cisstParameterTypes/prmVelocityCartesianGet.h>


void prmVelocityCartesianGetTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmVelocityCartesianGet velocity;
    prmTestGenericObjectConstructor(velocity);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(velocity);
    vctRandom(velocity.VelocityLinear(), -10.0, 10.0);
    vctRandom(velocity.VelocityAngular(), -10.0, 10.0);
    prmVelocityCartesianGet velocityCopy(velocity);
    prmTestGenericObjectCopyConstructor(velocity, velocityCopy);
    CPPUNIT_ASSERT(velocity.VelocityLinear().Equal(velocityCopy.VelocityLinear()));
    CPPUNIT_ASSERT(velocity.VelocityAngular().Equal(velocityCopy.VelocityAngular()));
}


void prmVelocityCartesianGetTest::TestSerialize(void)
{
    prmVelocityCartesianGet initial, final;
    // test part inherited from mtsGenericObject
    prmSetAndTestGenericObjectSerialization(initial);

    vctRandom(initial.VelocityLinear(), -10.0, 10.0);
    vctRandom(initial.VelocityAngular(), -10.0, 10.0);
    std::stringstream serializationStream;
    initial.SerializeRaw(serializationStream);
    final.DeSerializeRaw(serializationStream);

    CPPUNIT_ASSERT(final.VelocityLinear().Equal(initial.VelocityLinear()));
    CPPUNIT_ASSERT(final.VelocityAngular().Equal(initial.VelocityAngular()));
}
