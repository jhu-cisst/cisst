// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-16
//
// Copyright (c) 2010-2014 Johns Hopkins University

/*!
  \file
  \brief Define an internal command for cisstMultiTask
*/


#ifndef _mtsCommandQueuedVoidReturn_h
#define _mtsCommandQueuedVoidReturn_h

#include <cisstMultiTask/mtsCommandVoidReturn.h>
#include <cisstMultiTask/mtsCommandRead.h>
#include <cisstMultiTask/mtsQueue.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class mtsCommandWriteBase;

/*!
  \ingroup cisstMultiTask

 */

template <class _Base>
class mtsCommandQueuedVoidReturnBase: public _Base
{
public:
    typedef _Base BaseType;

    /*! This type. */
    typedef mtsCommandQueuedVoidReturnBase<_Base> ThisType;

    typedef typename _Base::CallableType CallableType;

protected:
    /*! Mailbox used to queue the commands */
    mtsMailBox * MailBox;

    size_t ArgumentQueueSize; // size used for queues

    /*! Queue to store pointer to return value */
    mtsQueue<mtsGenericObject *> ReturnsQueue;

    /*! Queue for return events (to send result to caller) */
    mtsQueue<mtsCommandWriteBase *> FinishedEventQueue;

private:
    /*! Private default constructor to prevent use. */
    mtsCommandQueuedVoidReturnBase(void);

    /*! Private copy constructor to prevent copies */
    mtsCommandQueuedVoidReturnBase(const ThisType & CMN_UNUSED(other));

public:

    mtsCommandQueuedVoidReturnBase(const CallableType & callable, const std::string & name,
                                   const mtsGenericObject * resultPrototype,
                                   mtsMailBox * mailBox, size_t size);

    /*! Destructor */
    virtual ~mtsCommandQueuedVoidReturnBase();

    virtual std::string GetClassName(void) const;

    virtual ThisType * Clone(mtsMailBox * mailBox, size_t size) const;

    // virtual method defined in base class
    mtsExecutionResult Execute(mtsGenericObject & result);

    // virtual method defined in base class
    mtsExecutionResult Execute(mtsGenericObject & result,
                               mtsCommandWriteBase * finishedEventHandler);

    std::string GetMailBoxName(void) const;

    virtual mtsGenericObject * ReturnGet(void) {
        mtsGenericObject* result = nullptr;
        ReturnsQueue.Get(result);
        return result;
    }

    virtual mtsCommandWriteBase * FinishedEventGet(void) {
        mtsCommandWriteBase* finishedEvent = nullptr;
        FinishedEventQueue.Get(finishedEvent);
        return finishedEvent;
    }

    void ToStream(std::ostream & outputStream) const;
};


typedef mtsCommandQueuedVoidReturnBase<mtsCommandVoidReturn> mtsCommandQueuedVoidReturn;
typedef mtsCommandQueuedVoidReturnBase<mtsCommandRead> mtsCommandQueuedRead;

// Declare specializations before first instantiations
template <> std::string mtsCommandQueuedVoidReturn::GetClassName(void) const;
template <> std::string mtsCommandQueuedRead::GetClassName(void) const;

#ifdef CISST_COMPILER_IS_MSVC
#pragma warning ( disable : 4661 )
template class CISST_EXPORT mtsCommandQueuedVoidReturnBase<mtsCommandVoidReturn>;
template class CISST_EXPORT mtsCommandQueuedVoidReturnBase<mtsCommandRead>;
#endif

#endif // _mtsCommandQueuedVoidReturn_h

