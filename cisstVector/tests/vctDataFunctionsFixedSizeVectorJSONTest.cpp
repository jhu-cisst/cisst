// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012-2014 Johns Hopkins University

#include "vctDataFunctionsFixedSizeVectorJSONTest.h"

#include <cisstVector/vctFixedSizeVector.h>
#include <cisstVector/vctDataFunctionsFixedSizeVectorJSON.h>
#include <cisstVector/vctRandomFixedSizeVector.h>

#include <json/json.h>

void vctDataFunctionsFixedSizeVectorJSONTest::TestVector(void)
{
    typedef vctFixedSizeVector<double, 7> DataType;
    DataType source, destination;
    vctRandom(source, -1.0, 1.0);
    Json::Value jsonValue;
    cmnDataJSON<DataType>::SerializeText(source, jsonValue["object"]);
    cmnDataJSON<DataType>::DeSerializeText(destination, jsonValue["object"]);
    CPPUNIT_ASSERT(source.Equal(destination));
}

CPPUNIT_TEST_SUITE_REGISTRATION(vctDataFunctionsFixedSizeVectorJSONTest);
