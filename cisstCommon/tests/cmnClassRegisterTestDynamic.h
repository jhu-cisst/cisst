// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2006-10-27
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _cmnClassRegisterTestDynamic_h
#define _cmnClassRegisterTestDynamic_h

#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnPortability.h>


// check if this module is build as a DLL, CMake defines the _EXPORTS
#ifdef CISST_COMPILER_IS_MSVC 
#undef CISST_EXPORT
#pragma warning (disable: 4275)
#ifdef cmnClassRegisterTestDynamic_EXPORTS
  #define CISST_EXPORT _declspec(dllexport)
#else
  #define CISST_EXPORT _declspec(dllimport)
#endif
#endif
#include <cisstCommon/cmnClassRegisterMacros.h>


class dynamicAllInline: public cmnGenericObject {
    CMN_DECLARE_SERVICES_EXPORT(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    inline dynamicAllInline(void) {}
    
    inline std::string Name(void) const {
        return this->Services()->GetName();
    }
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(dynamicAllInline);

class CISST_EXPORT dynamicNoInline: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    dynamicNoInline(void);

    std::string Name(void) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(dynamicNoInline);


#endif // _cmnClassRegisterTestDynamic_h

