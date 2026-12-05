// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2014-06-15
//
// Copyright (c) 2014 Johns Hopkins University

#include "vctDataFunctionsFixedSizeMatrixJSONTest.h"

#include <cisstVector/vctFixedSizeMatrix.h>
#include <cisstVector/vctDataFunctionsFixedSizeMatrixJSON.h>
#include <cisstVector/vctRandomFixedSizeMatrix.h>

#include <json/json.h>

void vctDataFunctionsFixedSizeMatrixJSONTest::TestMatrix(void)
{
    typedef vctFixedSizeMatrix<double, 7, 3> DataType;
    DataType source, destination;
    vctRandom(source, -1.0, 1.0);
    Json::Value jsonValue;
    cmnDataJSON<DataType>::SerializeText(source, jsonValue["object"]);
    cmnDataJSON<DataType>::DeSerializeText(destination, jsonValue["object"]);
    CPPUNIT_ASSERT(source.Equal(destination));
}

CPPUNIT_TEST_SUITE_REGISTRATION(vctDataFunctionsFixedSizeMatrixJSONTest);
