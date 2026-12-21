// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2007-04-08
//
// Copyright (c) 2007-2013 Johns Hopkins University

/*!
  \file
  \brief Declaration of cmnDeSerializer
*/
#pragma once

#ifndef _cmnDeSerializer_h
#define _cmnDeSerializer_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnTypeTraits.h>
#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnThrow.h>
#include <cisstCommon/cmnAssert.h>

#include <cstddef>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <array>
#include <type_traits>

#include <cisstCommon/cmnDataFunctionsString.h>
#include <cisstCommon/cmnExport.h>
/*!
  \brief De-serialization utility class.
  \ingroup cisstCommon

  This class allows to deserialize objects previously serialized using
  cmnSerializer.

  As each object serialized is identified by a unique class identifer
  defined at runtime (address of the object cmnClassServices), this
  class maintains a table of equivalence between the remote class
  identifiers and local class identifiers.  This class can be used to
  read both the class information and objects in any order as long as
  the class information for a specific object has been received before
  the object itself.

  \sa cmnSerializer cmnGenericObject
*/
class CISST_EXPORT cmnDeSerializer: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    /*! Type used to identify objects over the network.  It uses the
      services pointer but as the sender or receiver could be a 32
      or 64 bits OS, we use a data type that can handle both. */
    typedef unsigned long long int TypeId;

    /*! Constructor.

      \param inputStream any stream derived from
      <code>std::istream</code>.  The output stream must be created
      with the open flag <code>std::istream::binary</code>.
     */
    cmnDeSerializer(std::istream & inputStream);

    /*! Destructor */
    ~cmnDeSerializer();

    /*! Reset the list of types already received. */
    void Reset(void);

    /*! De-serialize an object from the input stream.  This method
      will create an object dynamically therefore the class of the
      object serialized must have been registered using the flag
      #CMN_DYNAMIC_CREATION (see cmnClassServices and
      cmnClassRegister).  This also requires to provide a default
      constructor for the given class.

      This method will deserialize one object only.  If the stream
      contains some class identifiers (pair of class name, remote
      class identifer) it will read them all until an object is found.

      \param serializeObject If true, object content is serialized.
             If false, only class services is serialized and object
             content is not serialized. True by default.

      \note As this method relies on binary deserialization, it might throw
      an exception.
    */
    cmnGenericObject * DeSerialize(const bool serializeObject = true);


    /*! De-serialize an object from the input stream.  This method
      will replace the object content by the data read from the input
      stream.  There is no dynamic creation involved.

      This method will deserialize one object only.  If the stream
      contains some class identifiers (pair of class name, remote
      class identifer) it will read them all until an object is found.

      \note As this method relies on binary deserialization, it might throw
      an exception.
    */
    template <class _elementType>
    inline void DeSerialize(_elementType & object, const bool serializeObject = true) {
        // get object services
        TypeId typeId;
        cmnData<TypeId>::DeSerializeBinary(typeId, this->InputStream, Format, Format);
        if (typeId == 0) {
            this->DeSerializeServices();
            // read again to deserialize coming object
            if (serializeObject) {
                this->DeSerialize(object);
            }
        } else {
            const const_iterator end = ServicesContainer.end();
            const const_iterator iterator = ServicesContainer.find(typeId);
            if (iterator == end) {
                cmnThrow("DeSerialize: Can't find corresponding class information");
            } else {
                cmnClassServicesBase * servicesPointerLocal = iterator->second;
                if (servicesPointerLocal != object.Services()) {
                    CMN_LOG_CLASS_RUN_ERROR << "DeSerialize: Object types don't match, local class = "
                        << servicesPointerLocal->GetName() << ", object class = " << object.Services()->GetName()
                        << std::endl;
                    cmnThrow("DeSerialize: Object types don't match");
                } else {
                    if (serializeObject) {
                        object.DeSerializeBinary(this->InputStream, Format, Format);
                    }
                }
            }
        }
    }


 private:
    /*! This method will read the class name and the remote type
        identifier from the input stream.

        It will then try to locate the local type identifier based on
        the class name by doing an STL string comparaison.  If the
        class doesn't exist on the de-serialization side, an exception
        is thrown (<code>std::runtime_error</code>).

        Once the local type identifier is found, this method stores
        the pair in a map.  If there is already an entry for the given
        remote identifier, a warning message is sent using
        #CMN_LOG_CLASS.
     */
    void DeSerializeServices(void) CISST_THROW(std::runtime_error);

    std::istream & InputStream;
    const cmnDataFormat Format;

    typedef std::map<TypeId, cmnClassServicesBase *> ServicesContainerType;
    typedef ServicesContainerType::value_type EntryType;

    typedef ServicesContainerType::const_iterator const_iterator;
    typedef ServicesContainerType::iterator iterator;

    ServicesContainerType ServicesContainer;
};


// Add services instantiation
CMN_DECLARE_SERVICES_INSTANTIATION(cmnDeSerializer)


#endif // _cmnDeSerialize_h

