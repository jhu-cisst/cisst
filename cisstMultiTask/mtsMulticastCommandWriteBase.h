// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2013 Johns Hopkins University

/*!
  \file
  \brief Defines a command with one argument sent to multiple interfaces
*/


#ifndef _mtsMulticastCommandWriteBase_h
#define _mtsMulticastCommandWriteBase_h


#include <cisstMultiTask/mtsCommandWriteBase.h>
#include <vector>

// Always include last
#include <cisstMultiTask/mtsExport.h>

/*!
  \ingroup cisstMultiTask

  This class contains a vector of two or more command objects.
  The primary use of this class is to send events to all observers.
 */
class CISST_EXPORT mtsMulticastCommandWriteBase: public mtsCommandWriteBase
{
public:
    typedef mtsCommandWriteBase BaseType;
    typedef std::vector<BaseType *> VectorType;

protected:
    VectorType Commands;

public:
    /*! Default constructor. Does nothing. */
    mtsMulticastCommandWriteBase(const std::string & name):
        BaseType(name)
    {}

    /*! Default destructor. Does nothing. */
    ~mtsMulticastCommandWriteBase() {}

    /*! Add a command to the composite. */
    virtual bool AddCommand(BaseType * command);

    /*! Remove a command from the composite. */
    virtual bool RemoveCommand(BaseType * command);

    /*! Execute all the commands in the composite. */
    virtual mtsExecutionResult Execute(const mtsGenericObject & argument,
                                       mtsBlockingType blocking) = 0;

    /* documented in base class */
    virtual void ToStream(std::ostream & outputStream) const;
};


#endif // _mtsMulticastCommandWriteBase_h

