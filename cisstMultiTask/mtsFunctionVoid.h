// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2007-2025 Johns Hopkins University

/*!
  \file
  \brief Defines a function object to use a void command (mtsCommandVoid)
*/

#ifndef _mtsFunctionVoid_h
#define _mtsFunctionVoid_h

#include <cisstMultiTask/mtsCommandBase.h>
#include <cisstMultiTask/mtsFunctionBase.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsFunctionVoid: public mtsFunctionBase {
 public:
    typedef mtsCommandVoid CommandType;
 protected:
    /*! Internal pointer to command.  Command pointer should be set
      when interfaces get connected. */
    CommandType * Command;

 public:
    /*! Default constructor.  Does nothing, use Bind before using. */
    mtsFunctionVoid();

    /*! Destructor. */
    ~mtsFunctionVoid();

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
    mtsExecutionResult operator()(void) const { return Execute(); }

    /*! Non-blocking call */
    mtsExecutionResult Execute(void) const;

    /*! Blocking call */
    mtsExecutionResult ExecuteBlocking(void) const;

    /*! Access to underlying command object. */
    mtsCommandVoid * GetCommand(void) const;

    // documented in base class
    void ToStream(std::ostream & outputStream) const;
};


#endif // _mtsFunctionVoid_h

