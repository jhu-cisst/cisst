// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012-2018 Johns Hopkins University

#pragma once

#ifndef _vctDataFunctionsDynamicVectorJSON_h
#define _vctDataFunctionsDynamicVectorJSON_h

#include <cisstCommon/cmnDataFunctionsJSON.h>
#include <cisstVector/vctDynamicVectorBase.h>

#if CISST_HAS_JSON
template <class _elementType>
class cmnDataJSON<vctDynamicVector<_elementType> >
{
public:
    typedef vctDynamicVector<_elementType> DataType;

    static void SerializeText(const DataType & vector,
                              Json::Value & jsonValue) {
        typedef typename DataType::const_iterator const_iterator;
        const const_iterator end = vector.end();
        const_iterator iter;
        int index = 0;
        for (iter = vector.begin();
             iter != end;
             ++index, ++iter) {
            cmnDataJSON<_elementType>::SerializeText(*iter, jsonValue[index]);
        }
    }

    static void DeSerializeText(DataType & vector,
                                const Json::Value & jsonValue)
        CISST_THROW(std::runtime_error)
    {
        // get the vector size from JSON and resize
        vector.SetSize(jsonValue.size());
        typedef typename DataType::iterator iterator;
        const iterator end = vector.end();
        iterator iter;
        int index = 0;
        for (iter = vector.begin();
             iter != end;
             ++index, ++iter) {
            cmnDataJSON<_elementType>::DeSerializeText(*iter, jsonValue[index]);
        }
    }
};

#endif // CISST_HAS_JSON

#endif // _vctDataFunctionsDynamicVectorJSON_h
