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


#ifndef _mtsCommandQueuedWriteReturn_h
#define _mtsCommandQueuedWriteReturn_h

#include <cisstMultiTask/mtsCommandWriteReturn.h>
#include <cisstMultiTask/mtsCommandQualifiedRead.h>
#include <cisstMultiTask/mtsCallableQualifiedReadBase.h>
#include <cisstMultiTask/mtsQueue.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

class mtsCommandWriteBase;

/*!
  \ingroup cisstMultiTask

 */

template <class _Base>
class mtsCommandQueuedWriteReturnBase: public _Base
{
public:
    typedef _Base BaseType;

    /*! This type. */
    typedef mtsCommandQueuedWriteReturnBase<_Base> ThisType;

    typedef typename _Base::CallableType CallableType;

protected:
    /*! Mailbox used to queue the commands */
    mtsMailBox * MailBox;

    size_t ArgumentQueueSize; // size used for queues

    /*! Queue to store arguments */
    mtsQueueGeneric ArgumentsQueue;

    /*! Queue to store pointer to return value */
    mtsQueue<mtsGenericObject *> ReturnsQueue;

    /*! Queue for return events (to send result to caller) */
    mtsQueue<mtsCommandWriteBase *> FinishedEventQueue;

private:
    /*! Private default constructor to prevent use. */
    mtsCommandQueuedWriteReturnBase(void);

    /*! Private copy constructor to prevent copies */
    mtsCommandQueuedWriteReturnBase(const ThisType & CMN_UNUSED(other));

public:

    /*! Constructor */
    mtsCommandQueuedWriteReturnBase(CallableType * callable, const std::string & name,
                                    const mtsGenericObject * argumentPrototype,
                                    const mtsGenericObject * resultPrototype,
                                    mtsMailBox * mailBox, size_t size);

    /*! Destructor */
    virtual ~mtsCommandQueuedWriteReturnBase();

    virtual std::string GetClassName(void) const;

    virtual ThisType * Clone(mtsMailBox * mailBox, size_t size) const;

    // virtual method defined in base class
    mtsExecutionResult Execute(const mtsGenericObject & argument,
                               mtsGenericObject & result);

    // virtual method defined in base class
    mtsExecutionResult Execute(const mtsGenericObject & argument,
                               mtsGenericObject & result,
                               mtsCommandWriteBase * finishedEventHandler);

    std::string GetMailBoxName(void) const;

    inline virtual mtsGenericObject * ArgumentPeek(void) {
        return ArgumentsQueue.Peek();
    }

    inline virtual mtsGenericObject * ArgumentGet(void) {
        return ArgumentsQueue.Get();
    }

    inline virtual mtsGenericObject * ReturnGet(void) {
        return *(ReturnsQueue.Get());
    }

    inline virtual mtsCommandWriteBase * FinishedEventGet(void) {
        return *(FinishedEventQueue.Get());
    }

    void ToStream(std::ostream & outputStream) const;
};

typedef mtsCommandQueuedWriteReturnBase<mtsCommandWriteReturn> mtsCommandQueuedWriteReturn;
typedef mtsCommandQueuedWriteReturnBase<mtsCommandQualifiedRead> mtsCommandQueuedQualifiedRead;

#ifdef CISST_COMPILER_IS_MSVC
#pragma warning ( disable : 4661 )
template class CISST_EXPORT mtsCommandQueuedWriteReturnBase<mtsCommandWriteReturn>;
template class CISST_EXPORT mtsCommandQueuedWriteReturnBase<mtsCommandQualifiedRead>;
#endif

#endif // _mtsCommandQueuedWriteReturn_h

