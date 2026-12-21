// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2004-05-04
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cisstMultiTask/mtsStateIndex.h>


std::string mtsStateIndex::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "Index = " << TimeIndex << ", Ticks = " << Ticks()
                 << ", Length = " << BufferLength;
    return outputStream.str();
}


void mtsStateIndex::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, TimeIndex, TimeTicks, BufferLength);
}

std::string mtsStateIndex::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + name + "TimeIndex"
        + delimiter + name + "TimeTicks"
        + delimiter + name + "BufferLength";
}

void mtsStateIndex::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, TimeIndex, TimeTicks, BufferLength);
}


void mtsStateIndex::SerializeBinary(std::ostream & outputStream) const
{
    cmnData<decltype(TimeIndex)>::SerializeBinary(TimeIndex, outputStream);
    cmnData<decltype(TimeTicks)>::SerializeBinary(TimeTicks, outputStream);
    cmnData<decltype(BufferLength)>::SerializeBinary(BufferLength, outputStream);
}


void mtsStateIndex::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    cmnData<decltype(TimeIndex)>::DeSerializeBinary(TimeIndex, inputStream, localFormat, remoteFormat);
    cmnData<decltype(TimeTicks)>::DeSerializeBinary(TimeTicks, inputStream, localFormat, remoteFormat);
    cmnData<decltype(BufferLength)>::DeSerializeBinary(BufferLength, inputStream, localFormat, remoteFormat);
}
