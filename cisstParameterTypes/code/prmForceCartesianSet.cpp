// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008-2009 Johns Hopkins University

#include <cisstParameterTypes/prmForceCartesianSet.h>

prmForceCartesianSet::~prmForceCartesianSet() {}

std::string prmForceCartesianSet::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << BaseType::HumanReadable();
    outputStream << "\nForce: " << this->ForceMember
                 << "\nMask: " << this->MaskMember;
    return outputStream.str();
}

void prmForceCartesianSet::SerializeText(std::ostream & output, char delimiter) const
{
    BaseType::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, ForceMember, MaskMember);
}

std::string prmForceCartesianSet::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return BaseType::SerializeDescription(delimiter, prefix)
        + delimiter + cmnData<decltype(ForceMember)>::SerializeDescription(ForceMember, delimiter, name + "Force")
        + delimiter + cmnData<decltype(MaskMember)>::SerializeDescription(MaskMember, delimiter, name + "Mask");
}

void prmForceCartesianSet::DeSerializeText(std::istream & input, char delimiter)
{
    BaseType::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, ForceMember, MaskMember);
}

void prmForceCartesianSet::SerializeBinary(std::ostream & outputStream) const
{
    BaseType::SerializeBinary(outputStream);
    cmnData<ForceType>::SerializeBinary(ForceMember, outputStream);
    cmnData<MaskType>::SerializeBinary(MaskMember, outputStream);
}

void prmForceCartesianSet::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<ForceType>::DeSerializeBinary(ForceMember, inputStream, localFormat, remoteFormat);
    cmnData<MaskType>::DeSerializeBinary(MaskMember, inputStream, localFormat, remoteFormat);
}
