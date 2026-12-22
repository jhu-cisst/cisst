// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Peter Kazanzides
// Created on: 2004-08-18
//
// Copyright (c) 2004-2012 Johns Hopkins University

#include <cisstCommon/cmnClassServicesBase.h>
#include <cisstCommon/cmnClassRegister.h>

cmnClassServicesBase::cmnClassServicesBase(const std::string & className, const std::type_info * typeInfo,
                                           const cmnClassServicesBase * parentServices,
                                           const std::string & libraryName):
    TypeInfoMember(typeInfo),
    ParentServices(parentServices),
    LibraryName(libraryName)
{
    NameMember = cmnClassRegister::Register(this, className);
}



const std::string & cmnClassServicesBase::GetName(void) const
{
    return (*NameMember);
}


const std::type_info * cmnClassServicesBase::TypeInfoPointer(void) const
{
    return TypeInfoMember;
}


const std::shared_ptr<spdlog::logger> & cmnClassServicesBase::Logger(void) const
{
    std::call_once(this->LoggerInitFlag, [this]() {
        const std::string name = this->NameMember ? *(this->NameMember) : std::string("cisst");
        this->ClassLogger = cmnLog::GetLogger(name);
    });
    return this->ClassLogger;
}


bool cmnClassServicesBase::IsDerivedFrom(const cmnClassServicesBase * parentServices) const
{
    const cmnClassServicesBase * curServices = this;
    while (curServices->ParentServices) {
        if (curServices->ParentServices == parentServices) {
            return true;
        }
        curServices = curServices->ParentServices;
    }
    return false;
}


const std::string & cmnClassServicesBase::GetLibraryName(void) const
{
    return this->LibraryName;
}
