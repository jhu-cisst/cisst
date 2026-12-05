// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-08-11
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnClassServices.h>
#include <cisstCommon/cmnLogger.h>

#include <sstream>

bool cmnGenericObject::ReconstructFrom(const cmnGenericObject & other) {
    const cmnClassServicesBase * services = this->Services();
#if 0
    // Following are now done in services->Create(this, other)

    // test that both objects are of the same type
    if (services != other.Services()) {
        return false;
    }
    // call destructor on the existing object
    services->Delete(this);
#endif
    // call copy constructor
    services->Create(this, other);
    return true;
}


std::string cmnGenericObject::ToString(void) const {
    std::stringstream outputStream;
    ToStream(outputStream);
    return outputStream.str();
}


void cmnGenericObject::ToStream(std::ostream & outputStream) const {
    outputStream << "Default output for class: " << Services()->GetName();
}


void cmnGenericObject::ToStreamRaw(std::ostream & outputStream, const char CMN_UNUSED(delimiter),
                                   bool CMN_UNUSED(headerOnly), const std::string & CMN_UNUSED(headerPrefix)) const {
    outputStream << Services()->GetName();
}


bool cmnGenericObject::FromStreamRaw(std::istream & CMN_UNUSED(inputStream),
                                     const char CMN_UNUSED(delimiter))
{
    return false;
}


void cmnGenericObject::SerializeRaw(std::ostream & CMN_UNUSED(outputStream)) const {
    CMN_LOG_CLASS_RUN_ERROR << "No serialization implemented for: " << Services()->GetName();
}


void cmnGenericObject::DeSerializeRaw(std::istream & CMN_UNUSED(inputStream)) {
    CMN_LOG_CLASS_RUN_ERROR << "No de-serialization implemented for: " << Services()->GetName();
}


cmnLogger::StreamBufType * cmnGenericObject::GetLogMultiplexer(void) const
{
    return cmnLogger::GetMultiplexer();
}
