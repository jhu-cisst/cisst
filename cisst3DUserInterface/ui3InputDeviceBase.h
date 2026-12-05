// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi, Simon DiMaio, Anton Deguet
// Created on: 2008-05-23
//
// Copyright (c) 2008 Johns Hopkins University

#ifndef _ui3InputDeviceBase_h
#define _ui3InputDeviceBase_h


#include <cisst3DUserInterface/ui3ForwardDeclarations.h>

/*!
 Abstract class that provides the structure for implementing interfaces between
 the SAW user interface manager and user input devices.
*/
class ui3InputDeviceBase
{
public:
    /*!
     Typedef for input device actions (for example: clicking, grabbing)
    */
    typedef unsigned int InputAction;

    /*!
     Constructor
    */
    ui3InputDeviceBase();

    /*!
     Destructor
    */
    virtual ~ui3InputDeviceBase();
};

#endif // _ui3InputDeviceBase_h

