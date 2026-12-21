// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-06-27
//
// Copyright (c) 2011-2012 Johns Hopkins University

#include "cmnDataFunctionsVectorTest.h"

#include <cisstCommon/cmnDataFunctionsString.h>
#include <cisstCommon/cmnDataFunctionsVector.h>
#include <cisstCommon/cmnDataFunctionsArray.h>
#include <cisstCommon/cmnDataFunctionsJSON.h>
#include <cisstCommon/cmnSerializer.h>
#include <cisstCommon/cmnDeSerializer.h>

void cmnDataFunctionsVectorTest::TestStandardContainers(void)
{
    const cmnDataFormat format;
    for (const std::vector<bool> & source : {std::vector<bool>{}, {false}, {true, false, true}}) {
        std::vector<bool> data;
        cmnData<std::vector<bool>>::Copy(data, source);
        CPPUNIT_ASSERT(data == source);

        std::stringstream text;
        cmnData<std::vector<bool>>::SerializeText(source, text, ',');
        data.clear();
        cmnData<std::vector<bool>>::DeSerializeText(data, text, ',');
        CPPUNIT_ASSERT(data == source);

        std::stringstream binary;
        cmnData<std::vector<bool>>::SerializeBinary(source, binary);
        data.clear();
        cmnData<std::vector<bool>>::DeSerializeBinary(data, binary, format, format);
        CPPUNIT_ASSERT(data == source);

        Json::Value json;
        cmnDataJSON<std::vector<bool>>::SerializeText(source, json);
        data.clear();
        cmnDataJSON<std::vector<bool>>::DeSerializeText(data, json);
        CPPUNIT_ASSERT(data == source);
    }

    typedef std::array<double, 3> ArrayType;
    const ArrayType source{0.3, 700.0, 0.5};
    ArrayType data{};
    cmnData<ArrayType>::Copy(data, source);
    CPPUNIT_ASSERT(data == source);
    CPPUNIT_ASSERT(!cmnData<ArrayType>::HumanReadable(source).empty());
    CPPUNIT_ASSERT(!cmnData<ArrayType>::SerializeDescription(source, ',').empty());

    std::stringstream text;
    cmnData<ArrayType>::SerializeText(source, text, ',');
    data.fill(0.0);
    cmnData<ArrayType>::DeSerializeText(data, text, ',');
    CPPUNIT_ASSERT(data == source);

    std::stringstream binary;
    cmnData<ArrayType>::SerializeBinary(source, binary);
    data.fill(0.0);
    cmnData<ArrayType>::DeSerializeBinary(data, binary, format, format);
    CPPUNIT_ASSERT(data == source);

    // Array elements can themselves own dynamic storage.
    const std::array<std::vector<double>, 2> nested{{{1.0, 2.0}, {}}};
    std::array<std::vector<double>, 2> nestedRestored;
    std::stringstream nestedBinary;
    using Nested = decltype(nestedRestored);
    cmnData<Nested>::SerializeBinary(nested, nestedBinary);
    cmnData<Nested>::DeSerializeBinary(nestedRestored, nestedBinary, format, format);
    CPPUNIT_ASSERT(nestedRestored == nested);

    using EmptyArray = std::array<double, 0>;
    CPPUNIT_ASSERT(cmnData<EmptyArray>::SerializeDescription(EmptyArray{}).empty());
}

void cmnDataFunctionsVectorTest::TestCopy(void)
{
    {
        typedef std::vector<int> VectorType;
        VectorType source, data;
        source.resize(10);
        for (size_t index = 0; index < source.size(); ++index) {
            source[index] = static_cast<int>(index);
        }
        cmnData<VectorType>::Copy(data, source);
        CPPUNIT_ASSERT_EQUAL(data.size(), source.size());
        for (size_t index = 0; index < source.size(); ++index) {
            CPPUNIT_ASSERT_EQUAL(data[index], source[index]);
        }
    }

    {
        typedef std::vector<double> VectorType;
        VectorType source, data;
        source.resize(10);
        for (size_t index = 0; index < source.size(); ++index) {
            source[index] = 1.0 / static_cast<double>(index);
        }
        cmnData<VectorType>::Copy(data, source);
        CPPUNIT_ASSERT_EQUAL(data.size(), source.size());
        for (size_t index = 0; index < source.size(); ++index) {
            CPPUNIT_ASSERT_EQUAL(data[index], source[index]);
        }
    }

    {
        typedef std::vector<double> SubVectorType;
        typedef std::vector<SubVectorType> VectorType;
        VectorType source, data;
        source.resize(10);
        for (size_t index = 0; index < source.size(); ++index) {
            source[index].resize(index);
            for (size_t subIndex = 0; subIndex < source[index].size(); ++subIndex) {
                source[index][subIndex] = static_cast<double>(subIndex);
            }
        }
        cmnData<VectorType>::Copy(data, source);
        CPPUNIT_ASSERT_EQUAL(data.size(), source.size());
        for (size_t index = 0; index < source.size(); ++index) {
            CPPUNIT_ASSERT_EQUAL(data[index].size(), source[index].size());
            for (size_t subIndex = 0; subIndex < source[index].size(); ++subIndex) {
                CPPUNIT_ASSERT_EQUAL(data[index][subIndex], source[index][subIndex]);
            }
        }
    }
}


void cmnDataFunctionsVectorTest::TestBinarySerializationStream(void)
{
    cmnDataFormat local, remote;

    std::stringstream stream;

    {
        typedef std::vector<double> SubVectorType;
        typedef std::vector<SubVectorType> VectorType;
        VectorType source, destination;
        source.resize(10);
        for (size_t index = 0; index < source.size(); ++index) {
            source[index].resize(index);
            for (size_t subIndex = 0; subIndex < source[index].size(); ++subIndex) {
                source[index][subIndex] = static_cast<double>(subIndex);
            }
        }

        cmnData<VectorType>::SerializeBinary(source, stream);
        cmnData<VectorType>::DeSerializeBinary(destination, stream, local, remote);
        CPPUNIT_ASSERT_EQUAL(destination.size(), source.size());
        for (size_t index = 0; index < source.size(); ++index) {
            CPPUNIT_ASSERT_EQUAL(destination[index].size(), source[index].size());
            for (size_t subIndex = 0; subIndex < source[index].size(); ++subIndex) {
                CPPUNIT_ASSERT_EQUAL(destination[index][subIndex], source[index][subIndex]);
            }
        }
    }
}


void cmnDataFunctionsVectorTest::TestTextSerializationStream(void)
{
}
