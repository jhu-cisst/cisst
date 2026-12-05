// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2005-05-02
//
// Copyright (c) 2005-2014 Johns Hopkins University

/*!
  \file
  \brief Defines base class for a queued void command.
*/

#ifndef _mtsCommandQueuedVoid_h
#define _mtsCommandQueuedVoid_h

#include <cisstMultiTask/mtsCommandVoid.h>
#include <cisstMultiTask/mtsMailBox.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class mtsCommandWriteBase;

class CISST_EXPORT mtsCommandQueuedVoid: public mtsCommandVoid
{
 public:
    /*! Base type */
    typedef mtsCommandVoid BaseType;

    /*! This type. */
    typedef mtsCommandQueuedVoid ThisType;

 protected:
    /*! Mailbox used to queue the commands */
    mtsMailBox * MailBox;
    /*! Queue of flags to indicate if the command is blocking or
      not */
    mtsQueue<mtsBlockingType> BlockingFlagQueue;

    /*! Queue for return events (to send result to caller) */
    mtsQueue<mtsCommandWriteBase *> FinishedEventQueue;

 private:
    /*! Private copy constructor to prevent copies */
    mtsCommandQueuedVoid(const ThisType & CMN_UNUSED(other));

 public:
    mtsCommandQueuedVoid(void);

    mtsCommandQueuedVoid(const mtsCallableVoid & callable,
                         const std::string & name,
                         mtsMailBox * mailBox,
                         size_t size);

    inline virtual ~mtsCommandQueuedVoid() {}


    virtual mtsCommandQueuedVoid * Clone(mtsMailBox * mailBox, size_t size) const;

    inline virtual void Allocate(unsigned int CMN_UNUSED(size)) {}

    /*! For a queued command, Execute means queueing the command.
      This method will return mtsExecutionResult::COMMAND_QUEUED if the command
      has been queued; it doesn't mean that the actual has been
      executed yet.  If the command has been disabled (see
      mtsCommandBase::Disable()), Execute will return
      mtsExecutionResult::COMMAND_DISABLED.  Finally, if the mailbox is full,
      Execute() will return mtsExecutionResult::INTERFACE_COMMAND_MAILBOX_FULL.
      This can happen if the task receiving the command doesn't process/empty
      its mailboxes fast enough. */
    mtsExecutionResult Execute(mtsBlockingType blocking);

    /*! This version of Execute includes a command pointer that the recipient
        can use to indicate when the command has been finished (e.g., for a
        blocking command) */
    mtsExecutionResult Execute(mtsBlockingType blocking,
                               mtsCommandWriteBase *finishedEventHandler);

    mtsBlockingType BlockingFlagGet(void);

    mtsCommandWriteBase *FinishedEventGet(void);

    std::string GetMailBoxName(void) const;

    void ToStream(std::ostream & outputStream) const;
};


#endif // _mtsCommandQueuedVoid_h
