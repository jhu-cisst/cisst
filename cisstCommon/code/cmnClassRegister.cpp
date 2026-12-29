// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Alvin Liem, Anton Deguet
// Created on: 2002-08-01
//
// Copyright (c) 2002-2018 Johns Hopkins University

#include <fstream>
#include <sstream>

#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnClassServices.h>
#include <cisstCommon/cmnLog.h>

cmnClassRegister* cmnClassRegister::Instance(void) {
    // create a static variable
    static cmnClassRegister instance;
    return &instance;
}


const std::string * cmnClassRegister::RegisterInstance(cmnClassServicesBase* classServicesPointer,
                                                       const std::string & className)
{
    cmnClassServicesBase * existingServicesPointer = FindClassServicesInstance(className);

    // check if this class is already registered
    if (existingServicesPointer != 0) {
        cmnLog::Logger()->error("cmnClassRegister::Register: class \"{}\" is already registered. You should not have this problem, this is a bug!", className);
    } else {
        std::pair<iterator, bool> insertionResult;
        EntryType newEntry(className, classServicesPointer);
        insertionResult = ServicesContainer.insert(newEntry);
        if (insertionResult.second) {
            if (cmnLog::IsCreated()) {
                cmnLog::Logger()->debug("cmnClassRegister::Register: class \"{}\" has been registered", className);
            }
            return &((*insertionResult.first).first);
        } else {
            cmnLog::Logger()->error("cmnClassRegister::Register: class \"{}\" can not be inserted. You should not have this problem, this is a bug!", className);
        }
    }
    return 0;
}


std::string cmnClassRegister::ToStringInstance(void) const {
    std::stringstream outputStream;
    ToStream(outputStream);
    return outputStream.str();
}


cmnClassServicesBase * cmnClassRegister::FindClassServicesInstance(const std::string & className)
{
    const_iterator iterator;
    const const_iterator end = ServicesContainer.end();
    cmnClassServicesBase * result = NULL;
    iterator = ServicesContainer.find(className);
    if (iterator != end) {
        result = iterator->second;
    }
    return result;
}


cmnClassServicesBase * cmnClassRegister::FindClassServicesInstance(const std::type_info & typeInfo)
{
    const_iterator iterator;
    const const_iterator end = ServicesContainer.end();
    cmnClassServicesBase * result = NULL;
    iterator = ServicesContainer.begin();
    while ((iterator != end) && (result == NULL)) {
        if (*((iterator->second)->TypeInfoPointer()) == typeInfo) {
            result = iterator->second;
        }
        iterator++;
    }
    return result;
}


cmnRegisteredObject * cmnClassRegister::Create(const std::string & className)
{
    cmnClassServicesBase * classServicesPointer = FindClassServices(className);
    if (classServicesPointer) {
        return (classServicesPointer->Create());
    }
    return NULL;
}


cmnRegisteredObject * cmnClassRegister::Create(const std::string & className,
                                            const cmnRegisteredObject & other) {
    cmnClassServicesBase * classServicesPointer = FindClassServices(className);
    if (classServicesPointer) {
        return (classServicesPointer->Create(other));
    }
    return NULL;
}


std::string cmnClassRegister::ToString(void)
{
    return Instance()->ToStringInstance();
}


void cmnClassRegister::ToStreamInstance(std::ostream & outputStream) const
{
    const_iterator iterator;
    const const_iterator end = ServicesContainer.end();
    outputStream << "Registered classes:" << std::endl;
    for (iterator = ServicesContainer.begin(); iterator != end; iterator++) {
        outputStream << " - " << iterator->first
                     << " (typeid name \"" << iterator->second->TypeInfoPointer()->name()
                     << "\" from library \"" << iterator->second->GetLibraryName() << "\")" << std::endl;
    }
}
