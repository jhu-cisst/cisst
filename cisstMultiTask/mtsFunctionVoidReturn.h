// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-16
//
// Copyright (c) 2010-2025 Johns Hopkins University

/*!
  \file
  \brief Defines a function object to use a void command (mtsCommandVoidReturn)
*/

#ifndef _mtsFunctionVoidReturn_h
#define _mtsFunctionVoidReturn_h

#include <cisstMultiTask/mtsFunctionBase.h>
#include <cisstMultiTask/mtsCommandVoidReturn.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsGenericObjectProxy.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsFunctionVoidReturn: public mtsFunctionBase {
 public:
    typedef mtsCommandVoidReturn CommandType;
 protected:
    CommandType * Command;

#ifndef SWIG
    template <typename _userType, bool>
    class ConditionalWrap {
    public:
        static mtsExecutionResult Call(const mtsFunctionVoidReturn * function,
                                       _userType & argument) {
            mtsGenericObjectProxyRef<_userType> argumentWrapped(argument);
            return function->ExecuteGeneric(argumentWrapped);
        }
    };
    template <typename _userType>
    class ConditionalWrap<_userType, true> {
    public:
        static mtsExecutionResult Call(const mtsFunctionVoidReturn * function,
                                       _userType & argument) {
            return function->ExecuteGeneric(argument);
        }
    };
#endif

 public:
    /*! Default constructor.  Does nothing, use Bind before using. */
    mtsFunctionVoidReturn();

    /*! Destructor. */
    ~mtsFunctionVoidReturn();

    // documented in base class
    bool Detach(void);

    // documented in base class
    bool IsValid(void) const;

    /*! Bind using a command pointer.  This allows to avoid
      querying by name from an interface.
      \param command Pointer on an existing command
      \result Boolean value, true if the command pointer is not null.
    */
    bool Bind(CommandType * command);

    /*! Overloaded operator to enable more intuitive syntax
      e.g., Command() instead of Command->Execute(). */
    mtsExecutionResult operator()(mtsGenericObject & result) const
    { return ExecuteGeneric(result); }

    virtual mtsExecutionResult ExecuteGeneric(mtsGenericObject & result) const;

#ifndef SWIG
	/*! Overloaded operator that accepts different argument types. */
    template <class _userType>
    mtsExecutionResult operator()(_userType & result) const
    { return Execute(result); }

    template <class _userType>
    mtsExecutionResult Execute(_userType & result) const {
        return Command ?
            ConditionalWrap<_userType, cmnIsDerivedFrom<_userType, mtsGenericObject>::IS_DERIVED>::Call(this, result)
            : mtsExecutionResult::FUNCTION_NOT_BOUND;
    }
#endif

    /*! Access to underlying command object. */
    CommandType * GetCommand(void) const;

    /*! Access to the command result prototype. */
    const mtsGenericObject * GetResultPrototype(void) const;

    /*! Human readable output to stream. */
    void ToStream(std::ostream & outputStream) const;
};


#endif // _mtsFunctionVoidReturn_h
