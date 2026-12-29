// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2006-10-27
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _cmnClassRegisterTestStatic_h
#define _cmnClassRegisterTestStatic_h

#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnRegisteredObject.h>


class staticAllInline: public cmnRegisteredObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION);

public:
    inline staticAllInline(void) {}
    
    inline std::string Name(void) const {
        return this->Services()->GetName();
    }
};

CMN_DECLARE_SERVICES_INSTANTIATION(staticAllInline);

class staticNoInline: public cmnRegisteredObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION);

public:
    staticNoInline(void);

    std::string Name(void) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION(staticNoInline);

#endif // _cmnClassRegisterTestStatic_h

