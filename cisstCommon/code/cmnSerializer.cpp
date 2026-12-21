// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2007-04-08
//
// Copyright (c) 2007-2013 Johns Hopkins University

#include <cisstCommon/cmnSerializer.h>

cmnSerializer::cmnSerializer(std::ostream & outputStream):
    OutputStream(outputStream)
{
    if (!OutputStream) {
        CMN_LOG_CLASS_INIT_ERROR << "Output stream provided is not valid" << std::endl;
    }
}

cmnSerializer::~cmnSerializer()
{
}

bool cmnSerializer::ServicesSerialized(const cmnClassServicesBase *servicesPointer) const {
    // search for services pointer to see if the information has been sent
    const const_iterator begin = ServicesContainer.begin();
    const const_iterator end = ServicesContainer.end();
    const_iterator found = std::find(begin, end, servicesPointer);
    return (found != end);
}

void cmnSerializer::Reset(void)
{
    ServicesContainer.clear();
}

void cmnSerializer::Serialize(const cmnGenericObject & object, const bool serializeObject) {
    // get object services and send information if needed
    const cmnClassServicesBase * servicesPointer = object.Services();
    this->SerializeServices(servicesPointer);
    // serialize the object preceeded by its type Id
    TypeId typeId = reinterpret_cast<TypeId>(servicesPointer);
    cmnData<TypeId>::SerializeBinary(typeId, this->OutputStream);
    if (serializeObject) {
        object.SerializeBinary(this->OutputStream);
    }
}


void cmnSerializer::SerializeServices(const cmnClassServicesBase * servicesPointer) {
    if (!ServicesSerialized(servicesPointer)) {
        // if the class "services" has not yet been sent
        CMN_LOG_CLASS_RUN_VERBOSE << "Sending information related to class " << servicesPointer->GetName() << std::endl;
        // sent the info with null pointer so that reader can
        // differentiate from other services pointers
        TypeId invalidClassServices = 0;
        cmnData<TypeId>::SerializeBinary(invalidClassServices, this->OutputStream);
        cmnData<std::string>::SerializeBinary(servicesPointer->GetName(), this->OutputStream);
        TypeId typeId = reinterpret_cast<TypeId>(servicesPointer);
        cmnData<TypeId>::SerializeBinary(typeId, this->OutputStream);
        ServicesContainer.push_back(servicesPointer);
    }
}


