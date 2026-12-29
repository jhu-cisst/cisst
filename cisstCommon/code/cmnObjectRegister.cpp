// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-10-05
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include <cisstCommon/cmnObjectRegister.h>
#include <cisstCommon/cmnLog.h>


cmnObjectRegister* cmnObjectRegister::Instance(void) {
    // create a static variable
    static cmnObjectRegister instance;
    return &instance;
}


bool cmnObjectRegister::RegisterInstance(const std::string & objectName,
                                         cmnRegisteredObject * objectPointer) {
    // try to find this object first
    iterator what = ObjectContainer.find(objectName);
    if (what == ObjectContainer.end()) {
        // verify that the pointer itself is not registered
        const iterator end = ObjectContainer.end();
        iterator iter = ObjectContainer.begin();
        iterator found = end;
        while ((iter != end) && (found == end)) {
            if (iter->second == objectPointer) {
                found = iter;
            }
            iter++;
        }
        if (found != end) {
            // pointer already registered
            cmnLog::Logger()->error("cmnObjectRegister: Registration failed. There is already a registered object with the address: {} (name: {})",
                                    fmt::ptr(objectPointer), found->first);
            return false;
        } else {
            // actually register
            ObjectContainer[objectName] = objectPointer;
            return true;
        }
    } else {
        // name already used
        cmnLog::Logger()->error("cmnObjectRegister: Registration failed. There is already a registered object with the name: {}",
                                objectName);
        return false;
    }
    return false;
}


bool cmnObjectRegister::RemoveInstance(const std::string & objectName) {
    if (ObjectContainer.erase(objectName) == 0) {
        cmnLog::Logger()->error("cmnObjectRegister: {} can not be removed from the register since it is not registered",
                                objectName);
        return false;
    }
    return true;
}


cmnRegisteredObject * cmnObjectRegister::FindObjectInstance(const std::string& objectName) const {
    cmnRegisteredObject * result = NULL;
    const_iterator what = ObjectContainer.find(objectName);
    if (what != ObjectContainer.end()) {
        result = what->second;
    }
    return result;
}


std::string cmnObjectRegister::FindNameInstance(cmnRegisteredObject * objectPointer) const {
    const const_iterator end = ObjectContainer.end();
    const_iterator iter = ObjectContainer.begin();
    const_iterator found = end;
    while ((iter != end) && (found == end)) {
        if (iter->second == objectPointer) {
            return iter->first;
        }
        iter++;
    }
    return "undefined";
}


void cmnObjectRegister::ToStreamInstance(std::ostream & outputStream) const {
    const_iterator iterator;
    const const_iterator end = ObjectContainer.end();
    for (iterator = ObjectContainer.begin(); iterator != end; iterator++) {
        outputStream << " " << iterator->first
                     << " (" << ((iterator->second)->Services())->GetName() << ")";
    }
}

