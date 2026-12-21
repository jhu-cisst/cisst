// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2007-04-08
//
// Copyright (c) 2007-2018 Johns Hopkins University

/*!
  \file
  \brief Declaration of cmnSerializer
*/
#pragma once

#ifndef _cmnSerializer_h
#define _cmnSerializer_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnTypeTraits.h>
#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnThrow.h>

#include <string>
#include <vector>
#include <array>
#include <fstream>
#include <cstddef>

#include <cisstCommon/cmnDataFunctionsString.h>
#include <cisstCommon/cmnExport.h>
/*!
  \brief Serialization utility class.
  \ingroup cisstCommon

  This class allows to serialize objects of different types (all
  derived from cmnGenericObject) as well as the information required
  to deserialize them (see cmnDeSerializer) to and from an STL output
  stream.

  The result is a sequence of class informations (i.e. class name as a
  string and unique identifier) and objects.  Each object is sent
  preceeded by its unique class identifier and class information is
  preceeded by a 0.  This allows cmnDeSerializer to determine what is
  currently deserialized.

  The unique identifer used is the address of the object
  cmnClassServices associated to each class.

  When an object needs to be serialized, the method Serialize will
  first verify that the class information (name and identifier) has
  already been serialized.  If this is not the case, it will serialize
  the class information and then the object itself.

  \sa cmnDeSerializer cmnGenericObject
*/
class CISST_EXPORT cmnSerializer: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:

    /*! Type used to identify objects over the network.  It uses the
      services pointer but as the sender or receiver could be a 32
      or 64 bits OS, we use a data type that can handle both. */
    typedef unsigned long long int TypeId;

    /*! Constructor.

      \param outputStream any stream derived from
      <code>std::ostream</code>.  The output stream must be created
      with the open flag <code>std::ostream::binary</code>.
     */
    cmnSerializer(std::ostream & outputStream);

    /*! Destructor */
    ~cmnSerializer();

    /*! Returns true if the services have already been serialized. */
    bool ServicesSerialized(const cmnClassServicesBase *servicesPointer) const;

    /*! Reset the list of types already sent. */
    void Reset(void);

    /*! Serialize an object.  This method will first verify that the
      information (cmnClassServices) related to the class of the
      object has been serialized using SerializeServices.  Once this
      is done, it will serialize the class identifier (pointer on the
      class information, see cmnClassServices and cmnClassRegister)
      and finally call the object's method <code>SerializeBinary</code>.

      \param object An object of a class derived from cmnGenericObject.  The
      class of the object must have the virtual method
      <code>SerializeBinary</code> re-defined to properly serialize the
      content of the object.
      \param serializeObject If true, object content is serialized.
             If false, only class services is serialized and object
             content is not serialized. True by default.

      \note As this method relies on cmnSerializeBinary, it might throw
      an exception.
     */
    void Serialize(const cmnGenericObject & object, const bool serializeObject = true);


    /*! Serialize the class information if needed.  This method will
      write the class name (as an STL string) and the type identifier
      used on the serialization end to the output stream.  The type
      identifier used is the address of the class services object
      (cmnClassServices).  To avoid sending the same information
      multiple times, this class (cmnSerializer) maintains a list of
      the class identifier already sent.

      It is important to note that a regular user doesn't need to use
      this method as the Serialize method performs this task.  It is
      provided for advanced users who need or want to serialize all
      the class information first and then serialize their objects.
      This can be used to avoid time delays while serializing and
      de-serializing objects.

      \param servicesPointer Pointer on object cmnClassServices.  Use
      cmnClassRegister::FindClassServices,
      <code>className::Services()</code> or
      <code>object.Services()</code> to retrieve the correct pointer.

      \note As this method relies on cmnSerializeBinary, it might throw
      an exception.
    */
    void SerializeServices(const cmnClassServicesBase * servicesPointer);


 private:

    std::ostream & OutputStream;

    /*! List of types already sent, uses the native pointer type */
    typedef std::list<const cmnClassServicesBase *> ServicesContainerType;
    typedef ServicesContainerType::const_iterator const_iterator;
    typedef ServicesContainerType::iterator iterator;

    ServicesContainerType ServicesContainer;
};


// Add services instantiation
CMN_DECLARE_SERVICES_INSTANTIATION(cmnSerializer)


#endif // _cmnSerialize_h
