// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-04-10
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisstParameterTypes/prmVelocityJointGet.h>

#include <cisstCommon/cmnDataFunctionsEigen.h>

prmVelocityJointGet::~prmVelocityJointGet() {}

void prmVelocityJointGet::SetSize(size_type size)
{
    VelocityMember.resize(size);
}

std::string prmVelocityJointGet::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << BaseType::HumanReadable();
    outputStream << " Velocity: " << VelocityMember;
    return outputStream.str();
}

void prmVelocityJointGet::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, VelocityMember);
}

std::string prmVelocityJointGet::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + cmnData<decltype(VelocityMember)>::SerializeDescription(VelocityMember, delimiter, name + "Velocity");
}

void prmVelocityJointGet::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, VelocityMember);
}

void prmVelocityJointGet::SerializeBinary(std::ostream & outputStream) const
{
    BaseType::SerializeBinary(outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(VelocityMember, outputStream);
}

void prmVelocityJointGet::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(VelocityMember, inputStream, localFormat, remoteFormat);
}
