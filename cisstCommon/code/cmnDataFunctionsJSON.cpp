// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-06-27
//
// Copyright (c) 2011-2025 Johns Hopkins University

#include <cisstCommon/cmnDataFunctionsJSON.h>
#include <cisstCommon/cmnAssert.h>

#if CISST_HAS_JSON

template <>
void cmnDataJSON<double, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<double, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<double>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asDouble();
}

template <>
void cmnDataJSON<float, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<float, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<float>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asFloat();
}

template <>
void cmnDataJSON<char, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<char, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<char>::DeSerializeText: empty JSON value");
    }
    std::string temp = jsonValue.asString();
    if (temp.size() != 1) {
        cmnThrow("cmnDataJSON<char>::DeSerializeText: string with more than one character");
    }
    data = temp[0];
}

template <>
void cmnDataJSON<int, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<int, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<int>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asInt();
}

template <>
void cmnDataJSON<unsigned int, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<unsigned int, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<unsigned int>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asUInt();
}

template <>
void cmnDataJSON<unsigned long int, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = Json::UInt64(data);
}
template <>
void cmnDataJSON<unsigned long int, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<unsigned long int>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asUInt64();
}

template <>
void cmnDataJSON<unsigned long long int, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = Json::UInt64(data);
}
template <>
void cmnDataJSON<unsigned long long int, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<unsigned long long int>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asUInt64();
}

template <>
void cmnDataJSON<bool, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<bool, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<bool>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asBool();
}

template <>
void cmnDataJSON<std::string, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<std::string, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    if (jsonValue.empty()) {
        cmnThrow("cmnDataJSON<std::string>::DeSerializeText: empty JSON value");
    }
    data = jsonValue.asString();
}

template <>
void cmnDataJSON<Json::Value, void>::SerializeText(const DataType & data, Json::Value & jsonValue) {
    jsonValue = data;
}
template <>
void cmnDataJSON<Json::Value, void>::DeSerializeText(DataType & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {
    data = jsonValue;
}

#endif // CISST_HAS_JSON
