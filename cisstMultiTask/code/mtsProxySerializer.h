// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung
// Created on: 2009-09-01
//
// Copyright (c) 2009-2014 Johns Hopkins University

/*!
  \file
  \brief Defines the base class for command proxy classes
*/

#ifndef _mtsProxySerializer_h
#define _mtsProxySerializer_h

#include <cisstCommon/cmnSerializer.h>
#include <cisstCommon/cmnDeSerializer.h>
#include <cisstMultiTask/mtsGenericObject.h>

/*!
  \ingroup cisstMultiTask

  This class provides the feature of serialization and deserialization for
  command proxy and function proxy classes.
*/
class mtsProxySerializer {
private:
    /*! Internal buffer for serialization and deserialization. */
    std::stringstream SerializationBuffer;
    std::stringstream DeSerializationBuffer;

    /*! Serializer and Deserializer. */
    cmnSerializer * Serializer;
    cmnDeSerializer * DeSerializer;

public:
    mtsProxySerializer() {
        Serializer = new cmnSerializer(SerializationBuffer);
        DeSerializer = new cmnDeSerializer(DeSerializationBuffer);
    }

    ~mtsProxySerializer() {
        delete Serializer;
        delete DeSerializer;
    }

    bool ServicesSerialized(const cmnClassServicesBase *servicesPointer) const {
        return Serializer->ServicesSerialized(servicesPointer);
    }

    void Reset(void) {
        Serializer->Reset();
        DeSerializer->Reset();
    }

    bool Serialize(const mtsGenericObject & originalObject, std::string & serializedObject) {
        try {
            SerializationBuffer.str("");
            Serializer->Serialize(originalObject);
            serializedObject = SerializationBuffer.str();
        } catch (const std::runtime_error &e) {
            CMN_LOG_RUN_ERROR << "Serialization failed: " << originalObject.HumanReadable() << std::endl;
            CMN_LOG_RUN_ERROR << e.what() << std::endl;
            serializedObject = "";
            return false;
        }
        return true;
    }

    bool SerializeStart(const mtsGenericObject & originalObject) {
        try {
            SerializationBuffer.str("");
            Serializer->Serialize(originalObject);
        } catch (const std::runtime_error &e) {
            CMN_LOG_RUN_ERROR << "Serialization failed: " << originalObject.HumanReadable() << std::endl;
            CMN_LOG_RUN_ERROR << e.what() << std::endl;
            return false;
        }
        return true;
    }

    bool SerializeNext(const mtsGenericObject & originalObject) {
        try {
            Serializer->Serialize(originalObject);
        } catch (const std::runtime_error &e) {
            CMN_LOG_RUN_ERROR << "Serialization failed: " << originalObject.HumanReadable() << std::endl;
            CMN_LOG_RUN_ERROR << e.what() << std::endl;
            return false;
        }
        return true;
    }

    bool SerializeEnd(const mtsGenericObject & originalObject, std::string & serializedObject) {
        try {
            Serializer->Serialize(originalObject);
            serializedObject = SerializationBuffer.str();
        } catch (const std::runtime_error &e) {
            CMN_LOG_RUN_ERROR << "Serialization failed: " << originalObject.HumanReadable() << std::endl;
            CMN_LOG_RUN_ERROR << e.what() << std::endl;
            serializedObject = "";
            return false;
        }
        return true;
    }

    bool DeSerialize(const std::string & serializedObject, mtsGenericObject & originalObject) {
        try {
            DeSerializationBuffer.str("");
            DeSerializationBuffer << serializedObject;
            DeSerializer->DeSerialize(originalObject);
        }  catch (const std::runtime_error &e) {
            originalObject.SetValid(false);
            CMN_LOG_RUN_ERROR << "DeSerialization failed: " << e.what() << std::endl;
            return false;
        }
        return true;
    }

    // DeSerialize the next object in the string that was passed to DeSerialize
    bool DeSerializeNext(mtsGenericObject & originalObject) {
        try {
            DeSerializer->DeSerialize(originalObject);
        }  catch (const std::runtime_error &e) {
            originalObject.SetValid(false);
            CMN_LOG_RUN_ERROR << "DeSerializeNext failed: " << e.what() << std::endl;
            return false;
        }
        return true;
    }

    // MJ: This method internally allocates memory. Caller should deallocate it.
    mtsGenericObject * DeSerialize(const std::string & serializedObject) {
        cmnGenericObject * deserializedObject = 0;
        try {
            DeSerializationBuffer.str("");
            DeSerializationBuffer << serializedObject;
            deserializedObject = DeSerializer->DeSerialize();
        }  catch (const std::runtime_error &e) {
            CMN_LOG_RUN_ERROR << "DeSerialization failed: " << e.what() << std::endl;
            return 0;
        }

        return dynamic_cast<mtsGenericObject*>(deserializedObject);
    }
};

#endif // _mtsProxySerializer_h
