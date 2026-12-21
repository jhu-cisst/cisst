// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-13
//
// Copyright (c) 2009-2020 Johns Hopkins University

/*!
  \file
  \brief Defines mtsGenericObject
*/

#ifndef _mtsGenericObject_h
#define _mtsGenericObject_h

#include <cisstCommon/cmnAccessorMacros.h>
#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnDataFunctions.h>
#include <cisstCommon/cmnSerializer.h>
#include <cisstCommon/cmnDeSerializer.h>

#include <cisstCommon/cmnDataFunctionsJSON.h>

// Always include last!
#include <cisstMultiTask/mtsExport.h>

#include <string>
#include <iostream>


/*!
  \brief Base class for data object in cisstMultiTask.

  \ingroup cisstMultiTask

  \sa cmnGenericObject
*/
class CISST_EXPORT mtsGenericObject: public cmnGenericObject {

    typedef cmnGenericObject BaseType;

    /*! Time stamp.  When used in conjunction with mtsStateTable, the
      time stamp will be automatically updated using
      AutomaticTimeStamp. */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(double, Timestamp);

    /*! Turn on/off automatic timestamping by the state table.  All
      objects stored in a state table can be automatically timestamped
      at the end of the Run method (see mtsTask and derived classes).
      If this flag is set to false, data objects will have to be
      timestamped manually.  This flag is set to true by default. */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, AutomaticTimestamp);

    /*! General flag used to indicate if the data is valid.  This flag
      has to be updated by the user.  This data member is initialized
      to false by the constructor. */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, Valid);

public:

    /*! Constructor, initialize Timestamp to 0 and Valid flag to
      false. */
    inline mtsGenericObject(void):
        cmnGenericObject(),
        TimestampMember(0.0),
        AutomaticTimestampMember(true),
        ValidMember(false)
    {}

    /*! Constructor with initialization for each member */
    inline mtsGenericObject(double timestamp, bool automaticTimestamp, bool valid):
        TimestampMember(timestamp),
        AutomaticTimestampMember(automaticTimestamp),
        ValidMember(valid)
    {}

    /*! Copy constructor */
    inline mtsGenericObject(const mtsGenericObject & other):
        cmnGenericObject(other),
        TimestampMember(other.TimestampMember),
        AutomaticTimestampMember(other.AutomaticTimestampMember),
        ValidMember(other.ValidMember)
    {}

    /*! Destructor.  Does nothing specific. */
    inline virtual ~mtsGenericObject(void)
    {}

    /*! Assignment operator */
    inline mtsGenericObject & operator = (const mtsGenericObject & other) {
        BaseType::operator = (other);
        TimestampMember = other.TimestampMember;
        AutomaticTimestampMember = other.AutomaticTimestampMember;
        ValidMember = other.ValidMember;
        return *this;
    }

    /*! Set timestamp if AutomaticTimeStamp is set to true. This is
      only meaningful if the derived class contains a timestamp and
      overrides this method.
      \param timeStamp time stamp in seconds
      \returns true if time stamp was set. */
    bool SetTimestampIfAutomatic(double timestamp);

    std::string HumanReadable(void) const override;
    void SerializeText(std::ostream & outputStream, char delimiter = ',') const override;
    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override;
    void DeSerializeText(std::istream & inputStream, char delimiter = ',') override;
    void SerializeBinary(std::ostream & outputStream) const override;
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat,
                           const cmnDataFormat & remoteFormat) override;
};

template <> void CISST_EXPORT cmnData<mtsGenericObject, void>::Copy(mtsGenericObject & data, const mtsGenericObject & source);

template <> void CISST_EXPORT cmnData<mtsGenericObject, void>::SerializeBinary(const mtsGenericObject & data, std::ostream & outputStream) CISST_THROW(std::runtime_error);

template <> void CISST_EXPORT cmnData<mtsGenericObject, void>::DeSerializeBinary(mtsGenericObject & data, std::istream & inputStream,
                                                                           const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) CISST_THROW(std::runtime_error);

template <> void CISST_EXPORT cmnData<mtsGenericObject, void>::SerializeText(const mtsGenericObject & data, std::ostream & outputStream, const char delimiter) CISST_THROW(std::runtime_error);

template <> std::string CISST_EXPORT cmnData<mtsGenericObject>::SerializeDescription(const mtsGenericObject & data, const char delimiter, const std::string & userDescription);

template <> void CISST_EXPORT cmnData<mtsGenericObject, void>::DeSerializeText(mtsGenericObject & data, std::istream & inputStream, const char delimiter) CISST_THROW(std::runtime_error);

template <> std::string CISST_EXPORT cmnData<mtsGenericObject>::HumanReadable(const mtsGenericObject & data);

template <> void CISST_EXPORT cmnDataJSON<mtsGenericObject, void>::SerializeText(const mtsGenericObject & data, Json::Value & jsonValue);
template <> void CISST_EXPORT cmnDataJSON<mtsGenericObject, void>::DeSerializeText(mtsGenericObject & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error);

#endif // _mtsGenericObject_h
