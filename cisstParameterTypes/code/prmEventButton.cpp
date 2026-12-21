// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Rajesh Kumar
// Created on: 2008-04-08
//
// Copyright (c) 2008-2025 Johns Hopkins University

#include <cisstParameterTypes/prmEventButton.h>
#include <cisstCommon/cmnDataFunctionsEnumMacros.h>

CMN_DATA_SPECIALIZATION_FOR_ENUM(prmEventButton::EventType, int)

prmEventButton::~prmEventButton()
{
}

std::string prmEventButton::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << BaseType::HumanReadable();
    switch (this->Type()) {
        case prmEventButton::PRESSED:
            outputStream << " EventButton PRESSED";
            break;
        case prmEventButton::RELEASED:
            outputStream << " EventButton RELEASED";
            break;
        case prmEventButton::CLICKED:
            outputStream << " EventButton CLICKED";
            break;
        case prmEventButton::DOUBLE_CLICKED:
            outputStream << " EventButton DOUBLE_CLICKED";
            break;
        default:
            outputStream << " EventButton of unknown type, probably not yet set." << std::endl;
    }
    return outputStream.str();
}

void prmEventButton::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, TypeMember);
}

std::string prmEventButton::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + name + "Type";
}

void prmEventButton::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, TypeMember);
}

void prmEventButton::SerializeBinary(std::ostream & outputStream) const
{
    BaseType::SerializeBinary(outputStream);
    cmnData<decltype(TypeMember)>::SerializeBinary(TypeMember, outputStream);
}

void prmEventButton::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<decltype(TypeMember)>::DeSerializeBinary(TypeMember, inputStream, localFormat, remoteFormat);
}
