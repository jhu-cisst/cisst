// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include "prmForceCartesianGetTest.h"
#include "prmTestGenericObjectConstructor.h"
#include "prmSetAndTestGenericObjectSerialization.h"

#include <cisstVector/vctRandom.h>
#include <cisstParameterTypes/prmForceCartesianGet.h>


void prmForceCartesianGetTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmForceCartesianGet force;
    prmTestGenericObjectConstructor(force);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(force);
    vctRandom(force.Force(), -10.0, 10.0);
    prmForceCartesianGet forceCopy(force);
    prmTestGenericObjectCopyConstructor(force, forceCopy);
    CPPUNIT_ASSERT(force.Force().Equal(forceCopy.Force()));
}


void prmForceCartesianGetTest::TestSerialize(void)
{
    prmForceCartesianGet initial, final;
    // test part inherited from mtsGenericObject
    prmSetAndTestGenericObjectSerialization(initial);

    vctRandom(initial.Force(), -10.0, 10.0);
    std::stringstream serializationStream;
    initial.SerializeRaw(serializationStream);
    final.DeSerializeRaw(serializationStream);

    CPPUNIT_ASSERT(final.Force().Equal(initial.Force()));
}
