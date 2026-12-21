// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-06-27
//
// Copyright (c) 2011-2018 Johns Hopkins University

#pragma once
#ifndef _cmnDataFunctionsArray_h
#define _cmnDataFunctionsArray_h

#include <cisstCommon/cmnDataFunctions.h>
#include <cisstCommon/cmnDataFunctionsVectorHelpers.h>
#include <array>

// always include last
#include <cisstCommon/cmnExport.h>

template <class _elementType, size_t _size>
class cmnData<_elementType[_size]>
{
public:
    enum {IS_SPECIALIZED = 1};
    typedef _elementType * pointer;
    typedef const _elementType * const_pointer;

    static void Copy(pointer data, const_pointer source)
    {
        pointer dataPtr = data;
        const_pointer sourcePtr = source;
        for (size_t index = 0; index < _size; ++index, ++dataPtr, ++sourcePtr) {
            cmnData<_elementType>::Copy(*dataPtr, *sourcePtr);
        }
    }

    static std::string HumanReadable(const_pointer data)
    {
        const_pointer ptr = data;
        std::stringstream stringStream;
        stringStream << "[";
        for (size_t index = 0; index < _size; ++index, ++ptr) {
            if (index != 0) {
                stringStream << ", ";
            }
            stringStream << cmnData<_elementType>::HumanReadable(*ptr);
        }
        stringStream << "]";
        return stringStream.str();
    }

    static void SerializeText(const_pointer data,
                              std::ostream & outputStream,
                              const char delimiter = ',') CISST_THROW(std::runtime_error)
    {
        const_pointer ptr = data;
        for (size_t index = 0; index < _size; ++index, ++ptr) {
            if (index != 0) {
                outputStream << delimiter;
            }
            cmnData<_elementType>::SerializeText(*ptr, outputStream, delimiter);
        }
    }

    static void DeSerializeText(pointer data,
                                std::istream & inputStream,
                                const char delimiter = ',') CISST_THROW(std::runtime_error)
    {
        pointer ptr = data;
        for (size_t index = 0; index < _size; ++index, ++ptr) {
            if (index != 0) {
                cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "C Array");
            }
            cmnData<_elementType>::DeSerializeText(*ptr, inputStream, delimiter);
        }
    }

    static std::string SerializeDescription(const_pointer data,
                                            const char delimiter = ',',
                                            const std::string & userDescription = "v")
    {
        std::string prefix = (userDescription == "") ? "v[" : (userDescription + "[");
        std::stringstream indexSuffix;
        std::stringstream description;
        const_pointer ptr = data;
        for (size_t index = 0; index < _size; ++index, ++ptr) {
            if (index != 0) {
                description << delimiter;
            }
            indexSuffix.clear();
            indexSuffix.str(std::string());
            indexSuffix << index << "]";
            description << cmnData<_elementType>::SerializeDescription(*ptr, delimiter, prefix + indexSuffix.str());
        }
        return description.str();
    }

    static void SerializeBinary(const_pointer data, std::ostream & outputStream)
        CISST_THROW(std::runtime_error)
    {
        const_pointer ptr = data;
        for (size_t index = 0; index < _size; ++index, ++ptr) {
            cmnData<_elementType>::SerializeBinary(*ptr, outputStream);
        }
    }

    static void DeSerializeBinary(pointer data,
                                  std::istream & inputStream,
                                  const cmnDataFormat & localFormat,
                                  const cmnDataFormat & remoteFormat)
        CISST_THROW(std::runtime_error)
    {
        pointer ptr = data;
        for (size_t index = 0; index < _size; ++index, ++ptr) {
            cmnData<_elementType>::DeSerializeBinary(*ptr, inputStream, localFormat, remoteFormat);
        }
    }
};

template <class _elementType, size_t _size>
class cmnData<std::array<_elementType, _size>>
{
public:
    enum {IS_SPECIALIZED = 1};
    typedef std::array<_elementType, _size> DataType;

    static void Copy(DataType & data, const DataType & source)
    {
        for (size_t index = 0; index < _size; ++index) {
            cmnData<_elementType>::Copy(data[index], source[index]);
        }
    }

    static std::string HumanReadable(const DataType & data)
    {
        return cmnDataVectorHumanReadable(data);
    }

    static void SerializeText(const DataType & data, std::ostream & outputStream,
                              const char delimiter = ',')
    {
        cmnDataVectorSerializeText(data, outputStream, delimiter);
    }

    static void DeSerializeText(DataType & data, std::istream & inputStream,
                                const char delimiter = ',')
    {
        cmnDataVectorDeSerializeText(data, inputStream, delimiter);
    }

    static std::string SerializeDescription(const DataType & data, const char delimiter = ',',
                                            const std::string & userDescription = "v")
    {
        return cmnDataVectorSerializeDescription(data, delimiter, userDescription, false);
    }

    static void SerializeBinary(const DataType & data, std::ostream & outputStream)
    {
        cmnDataVectorSerializeBinary(data, outputStream);
    }

    static void DeSerializeBinary(DataType & data, std::istream & inputStream,
                                  const cmnDataFormat & localFormat,
                                  const cmnDataFormat & remoteFormat)
    {
        cmnDataVectorDeSerializeBinary(data, inputStream, localFormat, remoteFormat);
    }
};

#endif // _cmnDataFunctionsArray_h
