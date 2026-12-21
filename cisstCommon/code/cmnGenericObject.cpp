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


std::string cmnGenericObject::HumanReadable(void) const
{
    return Services()->GetName();
}

void cmnGenericObject::SerializeText(std::ostream & outputStream, char) const
{
    outputStream << Services()->GetName();
}

std::string cmnGenericObject::SerializeDescription(char, const std::string & prefix) const
{
    return prefix.empty() ? Services()->GetName() : prefix;
}

void cmnGenericObject::DeSerializeText(std::istream &, char)
{
    cmnThrow("DeSerializeText not implemented for " + Services()->GetName());
}

void cmnGenericObject::SerializeBinary(std::ostream &) const
{
    cmnThrow("SerializeBinary not implemented for " + Services()->GetName());
}

void cmnGenericObject::DeSerializeBinary(std::istream &, const cmnDataFormat &, const cmnDataFormat &)
{
    cmnThrow("DeSerializeBinary not implemented for " + Services()->GetName());
}

cmnLogger::StreamBufType * cmnGenericObject::GetLogMultiplexer(void) const
{
    return cmnLogger::GetMultiplexer();
}
