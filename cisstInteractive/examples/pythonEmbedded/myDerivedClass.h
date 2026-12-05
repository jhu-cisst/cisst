// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2011 Johns Hopkins University

#ifndef _myDerivedClass_h
#define _myDerivedClass_h


#include <vector>
#include <iostream>
#include <string>


#include <cisstCommon/cmnGenericObject.h>
#include <cisstVector/vctTypes.h>


// code required for the DLL generation
#ifdef myDerivedClass_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif
#include <cisstCommon/cmnExportMacros.h>
#undef CISST_THIS_LIBRARY_AS_DLL
// end of code for the DLL generation

class CISST_EXPORT myDerivedClass: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);
    
protected:
    vctDouble3 FixedSizeVectorMember;
    vctDoubleVec DynamicVectorMember;
    
public:

    myDerivedClass(void);

    virtual ~myDerivedClass() {}

    inline virtual void CommonMethod(void) {
        std::cout << "CommonMethod from derived (+= 5.0)" << std::endl;
        this->FixedSizeVectorMember += 5.0;
        this->DynamicVectorMember += 5.0;
    }

    inline vctDouble3 & FixedSizeVector(void) {
        return this->FixedSizeVectorMember;
    }

    inline const vctDouble3 & FixedSizeVector(void) const {
        return this->FixedSizeVectorMember;
    }

    inline vctDoubleVec & DynamicVector(void) {
        return this->DynamicVectorMember;
    }

    inline const vctDoubleVec & DynamicVector(void) const {
        return this->DynamicVectorMember;
    }

};

CMN_DECLARE_SERVICES_INSTANTIATION(myDerivedClass);

#endif // _myDerivedClass_h

