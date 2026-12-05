// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-03-19
//
// Copyright (c) 2010 Johns Hopkins University

#include <cisstCommon/cmnDeSerializer.h>
CMN_IMPLEMENT_SERVICES(cmnDeSerializer);

#include <cisstCommon/cmnGenericObjectProxy.h>
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnDouble);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnLong);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnULong);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnLongLong);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnULongLong);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnInt);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnUInt);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnShort);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnUShort);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnChar);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnUChar);
CMN_IMPLEMENT_SERVICES_TEMPLATED(cmnBool);

#include <cisstCommon/cmnPath.h>
CMN_IMPLEMENT_SERVICES(cmnPath);

#include <cisstCommon/cmnSerializer.h>
CMN_IMPLEMENT_SERVICES(cmnSerializer);
