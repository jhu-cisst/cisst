// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-04-08
//
// Copyright (c) 2007-2009 Johns Hopkins University

#ifndef _serializationClasses_h
#define _serializationClasses_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnGenericObject.h>

class classA: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

public:
    double Value;
    void SerializeRaw(std::ostream & outputStream) const override;
    void DeSerializeRaw(std::istream & inputStream) override;
};

// Add services instantiation
CMN_DECLARE_SERVICES_INSTANTIATION(classA)


class classB: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

public:
    std::string Value;
    void SerializeRaw(std::ostream & outputStream) const override;
    void DeSerializeRaw(std::istream & inputStream) override;
};

// Add services instantiation
CMN_DECLARE_SERVICES_INSTANTIATION(classB)


#endif // _serializationClasses_h
