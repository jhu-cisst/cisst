// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-06-16
//
// Copyright (c) 2014 Johns Hopkins University

#include "vctDataFunctionsDynamicMatrixJSONTest.h"

#include <cisstVector/vctDynamicMatrixTypes.h>
#include <cisstVector/vctRandomDynamicMatrix.h>

#include <json/json.h>

void vctDataFunctionsDynamicMatrixJSONTest::TestMatrix(void)
{
    typedef vctDynamicMatrix<double> DataType;
    DataType source, destination;
    source.SetSize(7, 3);
    vctRandom(source, -1.0, 1.0);
    Json::Value jsonValue;
    cmnDataJSON<DataType>::SerializeText(source, jsonValue["object"]);
    cmnDataJSON<DataType>::DeSerializeText(destination, jsonValue["object"]);
    CPPUNIT_ASSERT(source.Equal(destination));
}

CPPUNIT_TEST_SUITE_REGISTRATION(vctDataFunctionsDynamicMatrixJSONTest);
