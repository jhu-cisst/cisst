// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012-2013 Johns Hopkins University

#include "vctDataFunctionsDynamicVectorJSONTest.h"

#include <cisstVector/vctDynamicVectorTypes.h>
#include <cisstVector/vctDynamicMatrixTypes.h>
#include <cisstVector/vctRandomDynamicVector.h>
#include <cisstVector/vctRandomDynamicMatrix.h>

#include <json/json.h>

void vctDataFunctionsDynamicVectorJSONTest::TestVector(void)
{
    typedef vctDynamicVector<double> DataType;
    DataType source, destination;
    source.SetSize(10);
    destination.SetSize(10);
    vctRandom(source, -1.0, 1.0);
    Json::Value jsonValue;
    cmnDataJSON<DataType>::SerializeText(source, jsonValue["object"]);
    cmnDataJSON<DataType>::DeSerializeText(destination, jsonValue["object"]);
    CPPUNIT_ASSERT(source.Equal(destination));
}

CPPUNIT_TEST_SUITE_REGISTRATION(vctDataFunctionsDynamicVectorJSONTest);
