// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2004-08-18
//
// Copyright (c) 2004-2017 Johns Hopkins University

/*!
  \file
  \brief Defines cmnRegisteredObject
*/
#pragma once

#ifndef _cmnRegisteredObject_h
#define _cmnRegisteredObject_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnForwardDeclarations.h>
#include <cisstCommon/cmnLog.h>

#include <string>
#include <string_view>
#include <type_traits>
#include <iostream>

// Always include last
#include <cisstCommon/cmnExport.h>

/*!
  \brief Base class for objects participating in class registration and factories.

  \ingroup cisstCommon

  \sa cmnClassRegister cmnClassServiceBase
*/
class CISST_EXPORT cmnRegisteredObject {
public:

    /*! Destructor.  Does nothing specific. */
    virtual ~cmnRegisteredObject(void) {};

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

    virtual std::string HumanReadable(void) const;

    /*! Return the spdlog logger for this object. By default, returns the
      per-class logger from `Services()->Logger()`; `mtsComponent` overrides
      this to return the per-component instance logger. */
    virtual const std::shared_ptr<spdlog::logger> & Logger(void) const;
};


/*! Stream out operator. */
inline
std::ostream & operator << (std::ostream & output,
                            const cmnRegisteredObject & object) {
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


// the following header files are usually needed with cmnRegisteredObject
#include <cisstCommon/cmnClassServices.h>
#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnClassRegisterMacros.h>


#endif // _cmnRegisteredObject_h
