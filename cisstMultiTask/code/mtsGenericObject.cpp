// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-13
//
// Copyright (c) 2009-2018 Johns Hopkins University

#include <cisstMultiTask/mtsGenericObject.h>

#include <iostream>
#include <iomanip>

bool mtsGenericObject::SetTimestampIfAutomatic(double timestamp) {
    if (this->AutomaticTimestampMember) {
        this->SetTimestamp(timestamp);
        return true;
    }
    return false;
}


std::string mtsGenericObject::HumanReadable(void) const
{
    return cmnData<mtsGenericObject>::HumanReadable(*this);
}

void mtsGenericObject::SerializeText(std::ostream & output, char delimiter) const
{
    cmnData<mtsGenericObject>::SerializeText(*this, output, delimiter);
}

std::string mtsGenericObject::SerializeDescription(char delimiter, const std::string & prefix) const
{
    return cmnData<mtsGenericObject>::SerializeDescription(*this, delimiter, prefix);
}

void mtsGenericObject::DeSerializeText(std::istream & input, char delimiter)
{
    cmnData<mtsGenericObject>::DeSerializeText(*this, input, delimiter);
}

void mtsGenericObject::SerializeBinary(std::ostream & output) const
{
    cmnData<mtsGenericObject>::SerializeBinary(*this, output);
}

void mtsGenericObject::DeSerializeBinary(std::istream & input, const cmnDataFormat & localFormat,
                                         const cmnDataFormat & remoteFormat)
{
    cmnData<mtsGenericObject>::DeSerializeBinary(*this, input, localFormat, remoteFormat);
}

template <>
void cmnData<mtsGenericObject, void>::Copy(mtsGenericObject & data, const mtsGenericObject & source)
{
    data.Timestamp() = source.Timestamp();
    data.AutomaticTimestamp() = source.AutomaticTimestamp();
    data.Valid() = source.Valid();
}


template <>
void cmnData<mtsGenericObject, void>::SerializeBinary(const mtsGenericObject & data, std::ostream & outputStream)
    CISST_THROW(std::runtime_error)
{
    cmnData<double>::SerializeBinary(data.Timestamp(), outputStream);
    cmnData<bool>::SerializeBinary(data.AutomaticTimestamp(), outputStream);
    cmnData<bool>::SerializeBinary(data.Valid(), outputStream);
}


template <>
void cmnData<mtsGenericObject, void>::DeSerializeBinary(mtsGenericObject & data,
                                                  std::istream & inputStream,
                                                  const cmnDataFormat & localFormat,
                                                  const cmnDataFormat & remoteFormat)
    CISST_THROW(std::runtime_error)
{
    cmnData<double>::DeSerializeBinary(data.Timestamp(), inputStream, localFormat, remoteFormat);
    cmnData<bool>::DeSerializeBinary(data.AutomaticTimestamp(), inputStream, localFormat, remoteFormat);
    cmnData<bool>::DeSerializeBinary(data.Valid(), inputStream, localFormat, remoteFormat);
}


template <>
void cmnData<mtsGenericObject, void>::SerializeText(const mtsGenericObject & data, std::ostream & outputStream, const char delimiter)
    CISST_THROW(std::runtime_error)
{
    cmnData<double>::SerializeText(data.Timestamp(), outputStream, delimiter);
    outputStream << delimiter;
    cmnData<bool>::SerializeText(data.AutomaticTimestamp(), outputStream, delimiter);
    outputStream << delimiter;
    cmnData<bool>::SerializeText(data.Valid(), outputStream, delimiter);
}


template <>
std::string cmnData<mtsGenericObject>::SerializeDescription(const mtsGenericObject & data, const char delimiter, const std::string & userDescription)
{
    const std::string prefix = (userDescription == "") ? "" : (userDescription + ".");
    std::stringstream description;
    description << cmnData<double>::SerializeDescription(data.Timestamp(), delimiter, prefix + "Timestamp")
                << delimiter
                << cmnData<bool>::SerializeDescription(data.AutomaticTimestamp(), delimiter, prefix + "AutomaticTimestamp")
                << delimiter
                << cmnData<bool>::SerializeDescription(data.Valid(), delimiter, prefix + "Valid");
    return description.str();
}


template <>
void cmnData<mtsGenericObject, void>::DeSerializeText(mtsGenericObject & data, std::istream & inputStream, const char delimiter)
    CISST_THROW(std::runtime_error)
{
    cmnData<double>::DeSerializeText(data.Timestamp(), inputStream, delimiter);
    cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "mtsGenericObject");
    cmnData<bool>::DeSerializeText(data.AutomaticTimestamp(), inputStream, delimiter);
    cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "mtsGenericObject");
    cmnData<bool>::DeSerializeText(data.Valid(), inputStream, delimiter);
}


template <>
std::string cmnData<mtsGenericObject>::HumanReadable(const mtsGenericObject & data)
{
    std::stringstream output;
    output << "Timestamp (";
    if (data.AutomaticTimestamp()) {
        output << "auto";
    } else {
        output << "manual";
    }
    output << "): ";

    std::ios_base::fmtflags flags = output.flags();       // Save old flags
    output.setf(std::ios::fixed | std::ios::showpoint);
    output.precision(5);
    output  << data.Timestamp();
    output.flags(flags);                             // Restore old flags

    if (data.Valid()) {
        output << " (valid)";
    } else {
        output << " (invalid)";
    }
    return output.str();
}


template <>
void cmnDataJSON<mtsGenericObject, void>::SerializeText(const mtsGenericObject & data, Json::Value & jsonValue) {
    cmnDataJSON<double>::SerializeText(data.Timestamp(), jsonValue["Timestamp"]);
    cmnDataJSON<bool>::SerializeText(data.AutomaticTimestamp(), jsonValue["AutomaticTimestamp"]);
    cmnDataJSON<bool>::SerializeText(data.Valid(), jsonValue["Valid"]);
}

template <>
void cmnDataJSON<mtsGenericObject, void>::DeSerializeText(mtsGenericObject & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    Json::Value field;
    field = jsonValue["Timestamp"];
    if (!field.empty()) {
        cmnDataJSON<double>::DeSerializeText(data.Timestamp(), field);
    }
    field = jsonValue["AutomaticTimestamp"];
    if (!field.empty()) {
        cmnDataJSON<bool>::DeSerializeText(data.AutomaticTimestamp(), field);
    }
    field = jsonValue["Valid"];
    if (!field.empty()) {
        cmnDataJSON<bool>::DeSerializeText(data.Valid(), field);
    }
}

bool mtsGenericObject::ReconstructFrom(const mtsGenericObject & other)
{
    if (this == &other) {
        return true;
    }
    if (typeid(*this) != typeid(other)) {
        return false;
    }
    return Services()->Create(this, other);
}
