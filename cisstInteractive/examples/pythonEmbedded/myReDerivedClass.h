// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2007 Johns Hopkins University

#ifndef _myReDerivedClass_h
#define _myReDerivedClass_h


#include "myDerivedClass.h"

// code required for the DLL generation
#ifdef myReDerivedClass_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif
#include <cisstCommon/cmnExportMacros.h>
#undef CISST_THIS_LIBRARY_AS_DLL
// end of code for the DLL generation


class CISST_EXPORT myReDerivedClass: public myDerivedClass {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);
 public:
    inline myReDerivedClass(void): 
        myDerivedClass()
    {}
    
    inline ~myReDerivedClass() {}

    inline void CommonMethod(void) {
        std::cout << "CommonMethod from derived (+= 10.0)" << std::endl;
        this->FixedSizeVectorMember += 10.0;
        this->DynamicVectorMember += 10.0;
    }

    inline void DerivedMethod(void) {
        std::cout << "DerivedMethod (+= 20.0)" << std::endl;
        this->FixedSizeVectorMember += 20.0;
        this->DynamicVectorMember += 20.0;
    }
};

CMN_DECLARE_SERVICES_INSTANTIATION(myReDerivedClass);

#endif // _myReDerivedClass_h

