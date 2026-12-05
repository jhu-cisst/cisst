// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-10-05
//
// Copyright (c) 2010 Johns Hopkins University

/*!
  \file
  \brief Defines a base class for a callable object with no argument but returning a value
 */

#ifndef _mtsCallableWriteReturnBase_h
#define _mtsCallableWriteReturnBase_h

#include <cisstMultiTask/mtsExecutionResult.h>

/*!
  \ingroup cisstMultiTask

  A base class command object with an execute method that takes one
  argument argument and returns a result.  This pure virtual base
  class is derived to support either global functions or methods with
  the signature "void method(const _argumentType & argument,
  _resultType & result)" (non const) */
class mtsCallableWriteReturnBase
{
public:

    /*! The constructor. Does nothing */
    inline mtsCallableWriteReturnBase(void) {}

    /*! The destructor. Does nothing */
    inline virtual ~mtsCallableWriteReturnBase() {}

    /*! The execute method. Abstract method to be implemented by derived
      classes to run the actual operation on the receiver. */
    virtual mtsExecutionResult Execute(const mtsGenericObject & argument,
                                       mtsGenericObject & result) = 0;

    /*! Human readable description */
    virtual void ToStream(std::ostream & outputStream) const = 0;
};

/*! Stream out operator for all classes derived from mtsCallableWriteReturnBase.
  This operator uses the ToStream method so that the output can be
  different for each derived class. */
inline std::ostream & operator << (std::ostream & outputStream,
                                   const mtsCallableWriteReturnBase & callable) {
    callable.ToStream(outputStream);
    return outputStream;
}

#endif // _mtsCallableWriteReturnBase_h
