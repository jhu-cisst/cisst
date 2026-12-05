// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
//
// Copyright (c) 2005-2014 Johns Hopkins University

/*!
  \file
  \brief Define an internal command for cisstMultiTask
*/


#ifndef _mtsCommandFilteredQueuedWrite_h
#define _mtsCommandFilteredQueuedWrite_h

#include <cisstMultiTask/mtsCommandQueuedWrite.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

/*!
  \ingroup cisstMultiTask
 */

class CISST_EXPORT mtsCommandFilteredQueuedWrite: public mtsCommandQueuedWriteGeneric
{
public:
    typedef mtsCommandQueuedWriteGeneric BaseType;
    typedef mtsCommandFilteredQueuedWrite ThisType;

protected:
    mtsCommandQualifiedRead * ActualFilter;
    mtsGenericObject * FilterOutput;

private:
    /*! Private copy constructor to prevent copies */
    inline mtsCommandFilteredQueuedWrite(const ThisType & CMN_UNUSED(other));

public:

    mtsCommandFilteredQueuedWrite(mtsCommandQualifiedRead * actualFilter,
                                  mtsCommandWriteBase * actualCommand);

    mtsCommandFilteredQueuedWrite(mtsMailBox * mailBox,
                                  mtsCommandQualifiedRead * actualFilter,
                                  mtsCommandWriteBase * actualCommand,
                                  size_t size);

    virtual ~mtsCommandFilteredQueuedWrite();

    virtual mtsCommandFilteredQueuedWrite * Clone(mtsMailBox * mailBox, size_t size) const;

    /*! Return a pointer on the argument prototype */
    virtual const mtsGenericObject * GetArgumentPrototype(void) const;

    mtsExecutionResult Execute(const mtsGenericObject & argument,
                               mtsBlockingType blocking,
                               mtsCommandWriteBase *finishedEventHandler);
};


#endif // _mtsCommandFilteredQueuedWrite_h
