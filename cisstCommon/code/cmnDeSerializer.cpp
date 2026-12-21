// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2007-04-08
//
// Copyright (c) 2007-2013 Johns Hopkins University

#include <cisstCommon/cmnDeSerializer.h>
#include <memory>


cmnDeSerializer::cmnDeSerializer(std::istream & inputStream):
    InputStream(inputStream)
{
    if (!InputStream) {
        CMN_LOG_CLASS_INIT_ERROR << "Input stream provided is not valid" << std::endl;
    }
}

cmnDeSerializer::~cmnDeSerializer()
{
}

void cmnDeSerializer::Reset(void)
{
    ServicesContainer.clear();
}

cmnGenericObject * cmnDeSerializer::DeSerialize(const bool serializeObject) {
    cmnGenericObject * object = 0;
    // get object services
    TypeId typeId;
    cmnData<TypeId>::DeSerializeBinary(typeId, this->InputStream, Format, Format);
    if (typeId == 0) {
        this->DeSerializeServices();
        // read again to deserialize coming object
        if (serializeObject) {
            object = this->DeSerialize();
        }
    } else {
        const_iterator end = ServicesContainer.end();
        const_iterator iterator = ServicesContainer.find(typeId);
        if (iterator == end) {
            CMN_LOG_CLASS_RUN_ERROR << "DeSerialize(dynamic): Can't find class information for typeId = " << typeId 
                              << std::endl;
            cmnThrow("DeSerialize: Can't find corresponding class information");
        } else {
            cmnClassServicesBase * servicesPointerLocal = iterator->second;
            std::unique_ptr<cmnGenericObject> created(servicesPointerLocal->Create());
            if (!created) {
                cmnThrow("cmnDeSerialize::DeSerialize: Dynamic creation failed");
            }
            if (serializeObject) {
                created->DeSerializeBinary(this->InputStream, Format, Format);
            }
            object = created.release();
        }
    }
    return object;
}


void cmnDeSerializer::DeSerializeServices(void) CISST_THROW(std::runtime_error) {
    std::string className;
    cmnData<std::string>::DeSerializeBinary(className, this->InputStream, Format, Format);
    // look for local equivalent
    cmnClassServicesBase * servicesPointerLocal = cmnClassRegister::FindClassServices(className);
    if (servicesPointerLocal == 0) {
        cmnThrow(std::string("cmnDeSerializer::DeSerializeServices: Class name doesn't match any existing one:") + className);
    }
    // read remote one and add it to the list provided that we
    // don't already have it
    TypeId typeId;
    cmnData<TypeId>::DeSerializeBinary(typeId, this->InputStream, Format, Format);
    const const_iterator end = ServicesContainer.end();
    const const_iterator iterator = ServicesContainer.find(typeId);
    if (iterator != end) {
        CMN_LOG_CLASS_RUN_WARNING << "Class information for " << className << " has already been received" << std::endl;
    } else {
        EntryType newEntry(typeId, servicesPointerLocal);
        ServicesContainer.insert(newEntry);
    }
}
