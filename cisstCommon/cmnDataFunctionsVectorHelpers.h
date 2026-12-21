// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012-2020 Johns Hopkins University

#pragma once

#ifndef _cmnDataFunctionsVectorHelpers_h
#define _cmnDataFunctionsVectorHelpers_h

#include <type_traits>

template <class _vectorType>
void cmnDataVectorCopy(_vectorType & data,
                       const _vectorType & source)
{
    // resize destination if needed
    data.resize(source.size());
    typedef _vectorType VectorType;
    typedef typename VectorType::iterator iterator;
    typedef typename VectorType::const_iterator const_iterator;
    const const_iterator endSource = source.end();
    const_iterator iterSource = source.begin();
    iterator iterData = data.begin();
    for (;
         iterSource != endSource;
         ++iterSource, ++iterData) {
        if constexpr (std::is_same_v<typename _vectorType::value_type, bool>) {
            *iterData = *iterSource;
        } else {
            cmnData<typename _vectorType::value_type>::Copy(*iterData, *iterSource);
        }
    }
}

template <class _vectorType>
std::string cmnDataVectorHumanReadable(const _vectorType & data)
{
    std::stringstream stringStream;
    stringStream << "[";
    typedef _vectorType VectorType;
    typedef typename VectorType::const_iterator const_iterator;
    const const_iterator end = data.end();
    const const_iterator begin = data.begin();
    for (const_iterator iter = begin; iter != end; ++iter) {
        if (iter != begin) {
            stringStream << ", ";
        }
        stringStream << cmnData<typename _vectorType::value_type>::HumanReadable(*iter);
    }
    stringStream << "]";
    return stringStream.str();
}

template <class _vectorType>
void cmnDataVectorSerializeText(const _vectorType & data,
                                std::ostream & outputStream,
                                const char delimiter)
    CISST_THROW(std::runtime_error)
{
    typedef typename _vectorType::const_iterator const_iterator;
    const const_iterator begin = data.begin();
    const const_iterator end = data.end();
    for (const_iterator iter = begin; iter != end; ++iter) {
        if (iter != begin) {
            outputStream << delimiter;
        }
        cmnData<typename _vectorType::value_type>::SerializeText(*iter, outputStream, delimiter);
    }
}

template <class _vectorType>
void cmnDataVectorDeSerializeText(_vectorType & data,
                                  std::istream & inputStream,
                                  const char delimiter)
{
    // get data
    typedef typename _vectorType::iterator iterator;
    const iterator begin = data.begin();
    const iterator end = data.end();
    for (iterator iter = begin; iter != end; ++iter) {
        if (iter != begin) {
            cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "std::vector");
        }
        if constexpr (std::is_same_v<typename _vectorType::value_type, bool>) {
            // std::vector<bool> stores proxy references rather than bool references.
            bool value;
            cmnData<bool>::DeSerializeText(value, inputStream, delimiter);
            *iter = value;
        } else {
            cmnData<typename _vectorType::value_type>::DeSerializeText(*iter, inputStream, delimiter);
        }
    }
}

template <class _vectorType>
void cmnDataVectorDeSerializeTextResize(_vectorType & data,
                                        std::istream & inputStream,
                                        const char delimiter)
    CISST_THROW(std::runtime_error)
{
    // deserialize size
    size_t size;
    cmnData<size_t>::DeSerializeText(size, inputStream, delimiter);
    data.resize(size);
    if (size > 0) {
        cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "vctFixedSizeVectorBase");
        cmnDataVectorDeSerializeText(data, inputStream, delimiter);
    }
}

template <class _vectorType>
void cmnDataVectorDeSerializeTextCheckSize(_vectorType & data,
                                           std::istream & inputStream,
                                           const char delimiter)
    CISST_THROW(std::runtime_error)
{
    // deserialize size
    size_t size;
    cmnData<size_t>::DeSerializeText(size, inputStream, delimiter);
    if (data.size() != size) {
        cmnThrow("cmnDataDeSerializeText: vector size doesn't match");
        return;
    }
    if (size > 0) {
        cmnDataDeSerializeTextDelimiter(inputStream, delimiter, "vctFixedSizeVectorBase");
        cmnDataVectorDeSerializeText(data, inputStream, delimiter);
    }
}

template <class _vectorType>
std::string cmnDataVectorSerializeDescription(const _vectorType & data,
                                              const char delimiter,
                                              const std::string & userDescription,
                                              const bool serializeSize)
{
    std::string prefix = (userDescription == "") ? "v[" : (userDescription + "[");
    std::stringstream description;
    if (serializeSize) {
        description << cmnData<size_t>::SerializeDescription(data.size(), delimiter,
            userDescription.empty() ? "v.size" : userDescription + ".size");
    }
    size_t index = 0;
    for (const auto & element : data) {
        if (index != 0 || serializeSize) {
            description << delimiter;
        }
        description << cmnData<typename _vectorType::value_type>::SerializeDescription(
            element, delimiter, prefix + std::to_string(index++) + "]");
    }
    return description.str();
}

template <class _vectorType>
void cmnDataVectorSerializeBinary(const _vectorType & data,
                                  std::ostream & outputStream)
    CISST_THROW(std::runtime_error)
{
    typedef typename _vectorType::const_iterator const_iterator;
    const const_iterator end = data.end();
    const_iterator iter = data.begin();
    for (; iter != end; ++iter) {
        cmnData<typename _vectorType::value_type>::SerializeBinary(*iter, outputStream);
    }
}

template <class _vectorType>
void cmnDataVectorDeSerializeBinary(_vectorType & data,
                                    std::istream & inputStream,
                                    const cmnDataFormat & localFormat,
                                    const cmnDataFormat & remoteFormat)
    CISST_THROW(std::runtime_error)
{
    // deserialize data
    typedef typename _vectorType::iterator iterator;
    const iterator end = data.end();
    iterator iter = data.begin();
    for (; iter != end; ++iter) {
        if constexpr (std::is_same_v<typename _vectorType::value_type, bool>) {
            // std::vector<bool> stores proxy references rather than bool references.
            bool value;
            cmnData<bool>::DeSerializeBinary(value, inputStream, localFormat, remoteFormat);
            *iter = value;
        } else {
            cmnData<typename _vectorType::value_type>::DeSerializeBinary(*iter, inputStream, localFormat, remoteFormat);
        }
    }
}

template <class _vectorType>
void cmnDataVectorDeSerializeBinaryResize(_vectorType & data,
                                          std::istream & inputStream,
                                          const cmnDataFormat & localFormat,
                                          const cmnDataFormat & remoteFormat)
    CISST_THROW(std::runtime_error)
{
    // deserialize size and resize
    size_t size;
    cmnDataDeSerializeBinary_size_t(size, inputStream, localFormat, remoteFormat);
    data.resize(size);
    cmnDataVectorDeSerializeBinary(data, inputStream, localFormat, remoteFormat);
}

template <class _vectorType>
void cmnDataVectorDeSerializeBinaryCheckSize(_vectorType & data,
                                             std::istream & inputStream,
                                             const cmnDataFormat & localFormat,
                                             const cmnDataFormat & remoteFormat)
    CISST_THROW(std::runtime_error)
{
    // deserialize size and check
    size_t size;
    cmnDataDeSerializeBinary_size_t(size, inputStream, localFormat, remoteFormat);
    if (data.size() != size) {
        cmnThrow("cmnDataDeSerializeBinary: vector size doesn't match");
        return;
    }
    cmnDataVectorDeSerializeBinary(data, inputStream, localFormat, remoteFormat);
}

#endif // _cmnDataFunctionsVectorHelpers_h
