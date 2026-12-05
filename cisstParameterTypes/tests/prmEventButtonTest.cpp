// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#include "prmEventButtonTest.h"
#include "prmTestGenericObjectConstructor.h"
#include "prmSetAndTestGenericObjectSerialization.h"

#include <cisstVector/vctRandom.h>
#include <cisstParameterTypes/prmEventButton.h>


void prmEventButtonTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmEventButton eventButton(prmEventButton::PRESSED);
    prmTestGenericObjectConstructor(eventButton);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(eventButton);
    eventButton.Type() = prmEventButton::RELEASED;
    prmEventButton eventButtonCopy(eventButton);
    prmTestGenericObjectCopyConstructor(eventButton, eventButtonCopy);
    CPPUNIT_ASSERT(eventButton.Type() == eventButtonCopy.Type());
}


void prmEventButtonTest::TestSerialize(void)
{
    prmEventButton initial, final;
    // test part inherited from mtsGenericObject
    prmSetAndTestGenericObjectSerialization(initial);

    std::stringstream serializationStream;

    initial.Type() = prmEventButton::PRESSED;
    initial.SerializeRaw(serializationStream);
    final.DeSerializeRaw(serializationStream);
    CPPUNIT_ASSERT(final.Type() == initial.Type());

    initial.Type() = prmEventButton::RELEASED;
    initial.SerializeRaw(serializationStream);
    final.DeSerializeRaw(serializationStream);
    CPPUNIT_ASSERT(final.Type() == initial.Type());

    initial.Type() = prmEventButton::CLICKED;
    initial.SerializeRaw(serializationStream);
    final.DeSerializeRaw(serializationStream);
    CPPUNIT_ASSERT(final.Type() == initial.Type());

    initial.Type() = prmEventButton::DOUBLE_CLICKED;
    initial.SerializeRaw(serializationStream);
    final.DeSerializeRaw(serializationStream);
    CPPUNIT_ASSERT(final.Type() == initial.Type());
}
