// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisstCommon/cmnDataFormat.h>
#include <cisstParameterTypes/prmForceCartesianGet.h>

prmForceCartesianGet::~prmForceCartesianGet() {}

std::string prmForceCartesianGet::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "Force: " << ForceMember
                 << "\nMask: " << MaskMember;
    return outputStream.str();
}

void prmForceCartesianGet::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, ForceMember);
}

std::string prmForceCartesianGet::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + cmnData<decltype(ForceMember)>::SerializeDescription(ForceMember, delimiter, name + "Force");
}

void prmForceCartesianGet::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, ForceMember);
}

void prmForceCartesianGet::SerializeBinary(std::ostream & outputStream) const
{
    BaseType::SerializeBinary(outputStream);
    cmnData<ForceType>::SerializeBinary(ForceMember, outputStream);
}

void prmForceCartesianGet::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<ForceType>::DeSerializeBinary(ForceMember, inputStream, localFormat, remoteFormat);
}
