// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-06-11
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _mtsMacrosTestClasses_h
#define _mtsMacrosTestClasses_h

#include <cisstMultiTask/mtsGenericObject.h>

// Always include last
#include "mtsTestExport.h"

class CISST_EXPORT mtsMacrosTestClassA: public mtsGenericObject
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, 5);
    CMN_DECLARE_MEMBER_AND_ACCESSORS(double, Value);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsMacrosTestClassA);


class CISST_EXPORT mtsMacrosTestClassB
{
public:
    static size_t DefaultConstructorCalls;
    static size_t DestructorCalls;
    static size_t CopyConstructorCalls;

    mtsMacrosTestClassB(void);

    mtsMacrosTestClassB(const mtsMacrosTestClassB & other);

    ~mtsMacrosTestClassB();

    static void ResetAllCounters(void);

    double Value;

    /*! To stream human readable output */
    virtual void ToStream(std::ostream & outputStream) const {
        outputStream << this->Value << std::endl;
    }

    /*! Print in machine processable format */
    void ToStreamRaw(std::ostream & outputStream, const char CMN_UNUSED(delimiter) = ' ',
                     bool headerOnly = false, const std::string & headerPrefix = "") const {
        if (headerOnly) {
            outputStream << headerPrefix << "value";
        } else {
            outputStream << Value;
        }
    }

    void SerializeRaw(std::ostream & outputStream) const
    {
        cmnSerializeRaw(outputStream, this->Value);
    }

    void DeSerializeRaw(std::istream & inputStream)
    {
        cmnDeSerializeRaw(inputStream, this->Value);
    }

};

MTS_MULTIPLE_INHERITANCE_FROM_MTS_GENERIC(mtsMacrosTestClassB, mtsMacrosTestClassBProxy);


#endif // _mtsMacrosTestClasses_h
