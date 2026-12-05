// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _prmSetAndTestGenericObjectSerialization_h
#define _prmSetAndTestGenericObjectSerialization_h

#include <sstream>

// utility function to test the data member inherited from mtsGenericObject
template <class _elementType>
void prmSetAndTestGenericObjectSerialization(_elementType & initial)
{
    initial.Timestamp() = 3.1435;
    initial.AutomaticTimestamp() = !initial.AutomaticTimestamp(); // do not use default value
    initial.Valid() = !initial.Valid();  // do not use default value
    
    std::stringstream serializationStream;
    initial.SerializeRaw(serializationStream);
    
    _elementType final;
    final.DeSerializeRaw(serializationStream);
    
    // check data inherited from mtsGenericObject
    CPPUNIT_ASSERT(initial.Timestamp() == final.Timestamp());
    CPPUNIT_ASSERT(initial.AutomaticTimestamp() == final.AutomaticTimestamp());
    CPPUNIT_ASSERT(initial.Valid() == final.Valid());
}

#endif // _prmSetAndTestGenericObjectSerialization_h
