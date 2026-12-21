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


class CISST_EXPORT mtsMacrosTestClass: public mtsGenericObject
{
protected:
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, 5);
    CMN_DECLARE_MEMBER_AND_ACCESSORS(double, Value);

public:
    static size_t DefaultConstructorCalls;
    static size_t DestructorCalls;
    static size_t CopyConstructorCalls;
    /*! Copy construction throws std::runtime_error once CopyConstructorCalls reaches this value. */
    static size_t CopyConstructorLimit;
    mtsMacrosTestClass();
    mtsMacrosTestClass(const mtsMacrosTestClass & other);

    ~mtsMacrosTestClass();

    static void ResetAllCounters(void);

    /*! To stream human readable output */
    std::string HumanReadable(void) const override
    {
        std::ostringstream outputStream;
        outputStream << Value() << std::endl;
        return outputStream.str();
    }

    /*! Print in machine processable format */
    void SerializeText(std::ostream & output, char delimiter = ',') const override
    {
        mtsGenericObject::SerializeText(output, delimiter);
        cmnDataSerializeTextFields(output, delimiter, Value());
    }

    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override
    {
        const std::string name = prefix.empty() ? "" : prefix + ".";
        return mtsGenericObject::SerializeDescription(delimiter, prefix)
            + delimiter + name + "Value";
    }

    void DeSerializeText(std::istream & input, char delimiter = ',') override
    {
        mtsGenericObject::DeSerializeText(input, delimiter);
        cmnDataDeSerializeTextFields(input, delimiter, Value());
    }

    void SerializeBinary(std::ostream & outputStream) const override
    {
        cmnData<double>::SerializeBinary(Value(), outputStream);
    }

    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override
    {
        cmnData<double>::DeSerializeBinary(Value(), inputStream, localFormat, remoteFormat);
    }

};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsMacrosTestClass);

#endif // _mtsMacrosTestClasses_h
