// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2007-2026 Johns Hopkins University

/*!
  \file
  \brief Defines a base function object to allow heterogeneous containers of functions.
*/

#ifndef _mtsFunctionBase_h
#define _mtsFunctionBase_h

#include <cisstMultiTask/mtsExecutionResult.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstOSAbstraction/osaThreadSignal.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class mtsEventReceiverWrite;

class CISST_EXPORT mtsFunctionBase {

protected:
    /*! Default constructor. */
    mtsFunctionBase();
    virtual ~mtsFunctionBase();

    /*! Reference to an existing thread signal used to block the execution. */
    osaThreadSignal* ThreadSignal;

    /*! Event receiver for events containing return value or indication that
      blocking command has finished. */
    std::unique_ptr<mtsEventReceiverWrite> CompletionCommand;

public:
    /*! Detach the function from the command used.  Internally, sets the command pointer to 0 */
    virtual bool Detach(void) = 0;

    /*! Return whether function is valid (i.e., command pointer is non-zero) */
    virtual bool IsValid(void) const = 0;

    /*! Human readable output to stream. */
    virtual void ToStream(std::ostream & outputStream) const = 0;

    /*! Initialize the completion command (mtsEventReceiverWrite), creating it if necessary. */
    virtual void InitCompletionCommand(const std::string &name);

    /*! Delete the completion command (mtsEventReceiverWrite), if it exists. */
    virtual void DeleteCompletionCommand(void);

    /*! Set the thread signal used for blocking commands */
    void SetThreadSignal(osaThreadSignal* threadSignal);

    /*! Wait for internal thread signal */
    void ThreadSignalWait(void) const;

    /*! Wait for return value. */
    mtsExecutionResult WaitForResult() const;
};


/*! Stream out operator. */
inline std::ostream & operator << (std::ostream & output,
                                   const mtsFunctionBase & function) {
    function.ToStream(output);
    return output;
}


#endif // _mtsFunctionBase_h
