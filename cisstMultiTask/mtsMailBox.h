// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2007-09-05
//
// Copyright (c) 2007-2019 Johns Hopkins University

/*!
  \file
  \brief Defines a mailbox for communication between tasks.
*/

#ifndef _mtsMailBox_h
#define _mtsMailBox_h

#include <cisstMultiTask/mtsQueue.h>
#include <cisstMultiTask/mtsCallable.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsMailBox
{
    mtsQueue<mtsCommandBase *> CommandQueue;

    /*! Name provided for logs */
    std::string Name;

    /*! Command to execute after a command is queued.  This command has
      to be provided when the mail box is constructed.  This
      mechanism is used by mtsTaskFromSignal to wake up the task's
      thread. */
    mtsCallableVoid PostCommandQueuedCallable;

    /*! Command executed after a command is de-queued.  This is
      used for blocking commands in order to trigger an event sent
      back to the caller.  The caller's required interface needs to
      provide an event handler that is not queued. */
    mtsCommandVoid * PostCommandDequeuedCommand;

    /*! Command executed after a command with return is de-queued.
      This is used for blocking commands in order to trigger an event
      sent back to the caller.  The caller's required interface needs
      to provide an event handler that is not queued. */
    mtsCommandVoid * PostCommandReturnDequeuedCommand;

    /*! Method to genereate finished event, if needed. This will eventually replace
      the TriggerPostQueuedCommandIfNeeded method. */
    void TriggerFinishedEventIfNeeded(const std::string &commandName, mtsCommandWriteBase *finishedEvent,
                                      mtsGenericObject *resultPointer, const mtsExecutionResult &result) const;

public:
    class Reservation
    {
        friend class mtsMailBox;

        mtsMailBox & MailBox;
        decltype(CommandQueue)::Reservation Slot;

        Reservation(mtsMailBox & mailbox, mtsCommandBase * command)
            : MailBox(mailbox), Slot(mailbox.CommandQueue.Reserve(command))
        {}

    public:
        explicit operator bool() const { return static_cast<bool>(Slot); }

        void commit()
        {
            if (!Slot) {
                return;
            }
            Slot.commit();
            // The consumer must be able to see the command when it wakes.
            if (MailBox.PostCommandQueuedCallable) {
                MailBox.PostCommandQueuedCallable();
            }
        }

        void rollback() noexcept { Slot.rollback(); }
    };

    mtsMailBox(const std::string & name,
               size_t size,
               const mtsCallableVoid & postCommandQueuedCallable = mtsCallableVoid());

    ~mtsMailBox(void);

    /*! Get the mailbox's name */
    const std::string & GetName(void) const;

    /*! Reserve a slot for a command. Commit it after committing its argument queues. */
    Reservation Reserve(mtsCommandBase * command);

    /*! Execute the oldest command queued. */
    bool ExecuteNext(void);

    /*! Resize the mailbox, i.e. resizes the underlying queue of
      commands.  This command is not thread safe and shouldn't be used
      if commands are already queued or can be queued.  The SetSize
      methods deletes whatever command has been queued. */
    void SetSize(size_t size);

    /*! Returns true if mailbox is empty. */
    bool IsEmpty(void) const;

    /*! Returns true if mailbox is full. */
    bool IsFull(void) const;

    /*! Returns number of elements available in mailbox, i.e. the number
      of slots used. */
    size_t GetAvailable(void) const;

    /*! Set the command to be called after a blocking command is
      de-queued and executed.  This can be used to call a trigger for
      event.  The event handler on the client site can then raise a
      thread signal. */
    void SetPostCommandDequeuedCommand(mtsCommandVoid * command);
    mtsCommandVoid *GetPostCommandDequeuedCommand(void) const;

    /*! Set the command to be called after a blocking command with
      return value is de-queued and executed.  This can be used to
      call a trigger for event.  The event handler on the client site
      can then raise a thread signal. */
    void SetPostCommandReturnDequeuedCommand(mtsCommandVoid * command);
    mtsCommandVoid *GetPostCommandReturnDequeuedCommand(void) const;

};


#endif // _mtsMailbox_h
