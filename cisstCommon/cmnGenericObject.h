// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-08-18
//
// Copyright (c) 2004-2017 Johns Hopkins University

/*!
  \file
  \brief Defines cmnGenericObject
*/
#pragma once

#ifndef _cmnGenericObject_h
#define _cmnGenericObject_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnForwardDeclarations.h>
#include <cisstCommon/cmnLog.h>
#include <cisstCommon/cmnThrow.h>
#include <cisstCommon/cmnDataFormat.h>

#include <string>
#include <string_view>
#include <type_traits>
#include <iostream>

#include <json/json.h>

// Always include last
#include <cisstCommon/cmnExport.h>

/*!
  \brief Base class for high level objects.

  \ingroup cisstCommon

  \sa cmnClassRegister cmnClassServiceBase
*/
class CISST_EXPORT cmnGenericObject {
public:

    /*! Destructor.  Does nothing specific. */
    virtual ~cmnGenericObject(void) {};

    /*! Pure virtual method to access the class services.  The derived
      classes should always declare and implement this method using
      the macros #CMN_DECLARE_SERVICES,
      #CMN_DECLARE_SERVICES_INSTANTIATION and #CMN_IMPLEMENT_SERVICES.
      In NO WAY, a user should redefine/overload this method
      otherwise.

      \return A pointer on the class services.  This points to the
      unique instance of cmnClassServiceBase for a given class.

      \sa cmnClassRegister cmnClassServiceBase
    */
    virtual const cmnClassServicesBase * Services(void) const = 0;

    /*! Use the placement new with the copy constructor to
      re-construct this object based on an existing one.  This method
      will call the destructor to free any memory allocated by the
      previous constructor. It is important to note that the memory
      allocated for the object itself is not freed/re-allocated and
      therefore the object's address remains valid.

      \other An object of the same type, if the types (class derived
      from cmnGenericObject) don't correspond the method will return
      false and will not call the destructor and copy constructor.

      \return false if the object other is not of the right type.
    */
    bool ReconstructFrom(const cmnGenericObject & other);

    virtual std::string HumanReadable(void) const;

    /*! Write delimited values, or return their corresponding column names. */
    virtual void SerializeText(std::ostream & outputStream, char delimiter = ',') const;
    virtual std::string SerializeDescription(char delimiter = ',',
                                             const std::string & prefix = "") const;
    virtual void DeSerializeText(std::istream & inputStream, char delimiter = ',');

    virtual void SerializeBinary(std::ostream & outputStream) const;
    virtual void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat,
                                   const cmnDataFormat & remoteFormat);

    /*! Return the spdlog logger for this object. By default, returns the
      per-class logger from `Services()->Logger()`; `mtsComponent` overrides
      this to return the per-component instance logger. */
    virtual const std::shared_ptr<spdlog::logger> & Logger(void) const;

    virtual void SerializeTextJSON(Json::Value & CMN_UNUSED(jsonValue)) const {};
    virtual void DeSerializeTextJSON(const Json::Value & CMN_UNUSED(jsonValue))
        CISST_THROW(std::runtime_error) {};
};


/*! Stream out operator. */
inline
std::ostream & operator << (std::ostream & output,
                            const cmnGenericObject & object) {
    output << object.HumanReadable();
    return output;
}

namespace cmnFmtDetail {
template <typename T, typename = void>
struct has_human_readable : std::false_type {};
template <typename T>
struct has_human_readable<T, std::void_t<decltype(std::declval<const T &>().HumanReadable())>>
    : std::is_convertible<decltype(std::declval<const T &>().HumanReadable()), std::string> {};
} // namespace cmnFmtDetail

namespace fmt {
template <typename T>
struct formatter<T, char, std::enable_if_t<cmnFmtDetail::has_human_readable<T>::value>>
    : formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const T & object, FormatContext & ctx) const {
        const std::string text = object.HumanReadable();
        return formatter<std::string_view>::format(text, ctx);
    }
};
}


// the following header files are usually needed with cmnGenericObject
#include <cisstCommon/cmnClassServices.h>
#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnClassRegisterMacros.h>


#endif // _cmnGenericObject_h
