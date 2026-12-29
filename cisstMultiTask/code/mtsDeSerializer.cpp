// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2007-04-08
//
// Copyright (c) 2007-2013 Johns Hopkins University

#include <cisstMultiTask/mtsDeSerializer.h>
#include <memory>


mtsDeSerializer::mtsDeSerializer(std::istream & inputStream):
    InputStream(inputStream)
{
    if (!InputStream) {
        cmnLog::Logger()->error("Input stream provided is not valid");
    }
}

mtsDeSerializer::~mtsDeSerializer()
{
}

void mtsDeSerializer::Reset(void)
{
    ServicesContainer.clear();
}

mtsGenericObject * mtsDeSerializer::DeSerialize(const bool serializeObject) {
    mtsGenericObject * object = 0;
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
            cmnLog::Logger()->error("DeSerialize(dynamic): Can't find class information for typeId = {}", typeId);
            cmnThrow("DeSerialize: Can't find corresponding class information");
        } else {
            cmnClassServicesBase * servicesPointerLocal = iterator->second;
            std::unique_ptr<cmnRegisteredObject> created(servicesPointerLocal->Create());
            if (!created) {
                cmnThrow("mtsDeSerializer::DeSerialize: Dynamic creation failed");
            }
            auto * data = dynamic_cast<mtsGenericObject *>(created.get());
            if (!data) {
                cmnThrow("mtsDeSerializer: Registered class is not a data object: " + servicesPointerLocal->GetName());
            }
            if (serializeObject) {
                data->DeSerializeBinary(this->InputStream, Format, Format);
            }
            created.release();
            object = data;
        }
    }
    return object;
}


void mtsDeSerializer::DeSerializeServices(void) CISST_THROW(std::runtime_error) {
    std::string className;
    cmnData<std::string>::DeSerializeBinary(className, this->InputStream, Format, Format);
    // look for local equivalent
    cmnClassServicesBase * servicesPointerLocal = cmnClassRegister::FindClassServices(className);
    if (servicesPointerLocal == 0) {
        cmnThrow(std::string("mtsDeSerializer::DeSerializeServices: Class name doesn't match any existing one:") + className);
    }
    // read remote one and add it to the list provided that we
    // don't already have it
    TypeId typeId;
    cmnData<TypeId>::DeSerializeBinary(typeId, this->InputStream, Format, Format);
    const const_iterator end = ServicesContainer.end();
    const const_iterator iterator = ServicesContainer.find(typeId);
    if (iterator != end) {
        cmnLog::Logger()->warn("Class information for {} has already been received", className);
    } else {
        EntryType newEntry(typeId, servicesPointerLocal);
        ServicesContainer.insert(newEntry);
    }
}
