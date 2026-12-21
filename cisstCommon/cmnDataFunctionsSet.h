// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-02-13
//
// Copyright (c) 2026 Johns Hopkins University

#pragma once
#ifndef _cmnDataFunctionsSet_h
#define _cmnDataFunctionsSet_h

#include <cisstCommon/cmnDataFunctions.h>
#include <set>
#include <cisstCommon/cmnDataFunctionsVectorHelpers.h>
#include <cisstCommon/cmnDataFunctionsJSON.h>

// always include last
#include <cisstCommon/cmnExport.h>

template <class _elementType>
class cmnData<std::set<_elementType> >
{
public:
    enum {IS_SPECIALIZED = 1};

    typedef std::set<_elementType> DataType;

    static void Copy(DataType & data, const DataType & source)
    {
        data = source;
    }

    static std::string HumanReadable(const DataType & data)
    {
        return cmnDataVectorHumanReadable(data);
    }

    static void SerializeText(const DataType & data,
                          std::ostream & outputStream,
                          const char delimiter = ',') CISST_THROW(std::runtime_error)
    {
        const size_t size = data.size();
        cmnData<size_t>::SerializeText(size, outputStream, delimiter);
        if (size > 0) {
            outputStream << delimiter;
            cmnDataVectorSerializeText(data, outputStream, delimiter);
        }
    }

    static void DeSerializeText(DataType & data,
                                std::istream & inputStream,
                                const char delimiter = ',') CISST_THROW(std::runtime_error)
    {
        data.clear();
        size_t size;
        cmnData<size_t>::DeSerializeText(size, inputStream, delimiter);
        for (size_t i = 0; i < size; ++i) {
            cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "std::set");
            _elementType element;
            cmnData<_elementType>::DeSerializeText(element, inputStream, delimiter);
            data.insert(element);
        }
    }

    static std::string SerializeDescription(const DataType & data,
                                            const char delimiter = ',',
                                            const std::string & userDescription = "v")
    {
        return cmnDataVectorSerializeDescription(data, delimiter, userDescription, true);
    }

    static void SerializeBinary(const DataType & data, std::ostream & outputStream)
        CISST_THROW(std::runtime_error)
    {
        cmnData<size_t>::SerializeBinary(data.size(), outputStream);
        cmnDataVectorSerializeBinary(data, outputStream);
    }

    static void DeSerializeBinary(DataType & data,
                                  std::istream & inputStream,
                                  const cmnDataFormat & localFormat,
                                  const cmnDataFormat & remoteFormat)
        CISST_THROW(std::runtime_error)
    {
        data.clear();
        size_t size;
        cmnDataDeSerializeBinary_size_t(size, inputStream, localFormat, remoteFormat);
        for (size_t i = 0; i < size; ++i) {
            _elementType element;
            cmnData<_elementType>::DeSerializeBinary(element, inputStream, localFormat, remoteFormat);
            data.insert(element);
        }
    }
};

template <class _elementType>
class cmnDataJSON<std::set<_elementType> >
{
public:
    typedef std::set<_elementType> DataType;

    static void SerializeText(const DataType & data, Json::Value & jsonValue)
    {
        typename DataType::const_iterator iter = data.begin();
        typename DataType::const_iterator end = data.end();
        int jsonIndex = 0;
        for (; iter != end; ++iter, ++jsonIndex) {
            cmnDataJSON<_elementType>::SerializeText(*iter, jsonValue[jsonIndex]);
        }
    }

    static void DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error)
    {
        data.clear();
        const int size = jsonValue.size();
        for (int jsonIndex = 0; jsonIndex < size; ++jsonIndex) {
            _elementType element;
            cmnDataJSON<_elementType>::DeSerializeText(element, jsonValue[jsonIndex]);
            data.insert(element);
        }
    }
};

#endif // _cmnDataFunctionsSet_h
