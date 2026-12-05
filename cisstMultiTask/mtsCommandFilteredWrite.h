// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
//
// Copyright (c) 2005-2014 Johns Hopkins University

/*!
  \file
  \brief Define an internal command for cisstMultiTask
*/


#ifndef _mtsCommandFilteredWrite_h
#define _mtsCommandFilteredWrite_h

#include <cisstMultiTask/mtsCommandWrite.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

/*!
  \ingroup cisstMultiTask
 */

class CISST_EXPORT mtsCommandFilteredWrite: public mtsCommandWriteBase
{
public:
    typedef mtsCommandWriteBase BaseType;
    typedef mtsCommandFilteredWrite ThisType;

protected:
    mtsCommandWriteBase * Command;
    mtsCommandQualifiedRead * Filter;
    mtsGenericObject * FilterOutput;

private:
    /*! Private copy constructor to prevent copies */
    inline mtsCommandFilteredWrite(const ThisType & CMN_UNUSED(other));

public:

    mtsCommandFilteredWrite(mtsCommandQualifiedRead * filter,
                            mtsCommandWriteBase * command);

    virtual ~mtsCommandFilteredWrite();

    /* documented in base class */
    mtsExecutionResult Execute(const mtsGenericObject & argument, mtsBlockingType blocking);

    inline mtsExecutionResult Execute(const mtsGenericObject & argument, mtsBlockingType blocking,
                                      mtsCommandWriteBase * CMN_UNUSED(finishedEventHandler)) {
        return Execute(argument, blocking);
    }

    /* documented in base class */
    const mtsGenericObject * GetArgumentPrototype(void) const;

    /* documented in base class */
    void ToStream(std::ostream & outputStream) const;
};


#endif // _mtsCommandFilteredWrite_h
