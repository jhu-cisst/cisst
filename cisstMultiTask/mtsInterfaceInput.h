// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
// Created on: 2008-11-13
//
// Copyright (c) 2008-2026 Johns Hopkins University

#ifndef _mtsInterfaceInput_h
#define _mtsInterfaceInput_h

#include <cisstMultiTask/mtsInterface.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

/*!
  \file
  \brief Declaration of mtsInterfaceInput
 */


/*!
  \ingroup cisstMultiTask

 */

class CISST_EXPORT mtsInterfaceInput: public mtsInterface
{
    friend class mtsManagerComponent;

 protected:

    /*! Default constructor. Does nothing, should not be used. */
    mtsInterfaceInput(void);

    /*! Pointer to output interface that we are connected to.
        We could instead use the Connection member in svlFilterInput. */
    mtsInterfaceOutput * InterfaceOutput;

    /*! Connection ID assigned by manager component. This is not really needed,
        but is maintained for historical reasons. */
    ConnectionIDType ConnectionID;

 public:

    /*! Constructor. Sets the name.

      \param interfaceName Name of input interface
    */
    mtsInterfaceInput(const std::string & interfaceName, mtsComponent * component);

    /*! Default destructor. */
    virtual ~mtsInterfaceInput();

    const mtsInterfaceOutput * GetConnectedInterface(void) const;

    ConnectionIDType GetConnectionID(void) const
    { return ConnectionID; }

    virtual bool CouldConnectTo(mtsInterfaceOutput * interfaceOutput) = 0;
    virtual bool ConnectTo(mtsInterfaceOutput * interfacePOutput) = 0;
    virtual bool Disconnect(void) = 0;
};


#endif // _mtsInterfaceInput_h
