// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2012-07-09
//
// Copyright (c) 2012-2018 Johns Hopkins University

#pragma once

#ifndef _vctDataFunctionsFixedSizeVectorJSON_h
#define _vctDataFunctionsFixedSizeVectorJSON_h

#include <cisstCommon/cmnDataFunctionsJSON.h>
#include <cisstVector/vctFixedSizeVectorBase.h>

#if CISST_HAS_JSON
template <class _elementType, vct::size_type _size>
class cmnDataJSON<vctFixedSizeVector<_elementType, _size> >
{
public:
    typedef vctFixedSizeVector<_elementType, _size> DataType;

    static void SerializeText(const DataType & vector, Json::Value & jsonValue)
    {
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

    static void DeSerializeText(DataType & vector, const Json::Value & jsonValue)
        CISST_THROW(std::runtime_error)
    {
        // make sure both vectors have the same size
        if (vector.size() != jsonValue.size()) {
            cmnThrow("cmnDataJSON<vctFixedSizeVector>::DeSerializeText: vector sizes don't match");
        }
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

#endif // _vctDataFunctionsFixedSizeVectorJSON_h
