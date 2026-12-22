// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-09-22
//
// Copyright (c) 2005-2007 Johns Hopkins University

/*!
  \file
  \brief Declaration of the template function cmnThrow
 */
#pragma once

#ifndef _cmnThrow_h
#define _cmnThrow_h


#include <cisstCommon/cmnLog.h>

#include <stdexcept>
#include <cstdlib>
#include <type_traits>

template <class _exceptionType>
[[noreturn]] inline void cmnThrow(const _exceptionType & except,
                                  spdlog::level::level_enum level = spdlog::level::err) {
    if constexpr (std::is_base_of_v<std::exception, _exceptionType>) {
        cmnLog::Logger()->log(level, "cmnThrow with std::exception ({})", except.what());
    } else {
        const std::exception * stdExcept = dynamic_cast<const std::exception *>(&except);
        if (stdExcept) {
            cmnLog::Logger()->log(level, "cmnThrow with std::exception ({})", stdExcept->what());
        } else {
            cmnLog::Logger()->log(level, "cmnThrow with non std::exception");
        }
    }
#ifdef CISST_CMN_THROW_DOES_ABORT
    cmnLog::Logger()->log(level, "cmnThrow is configured to abort() (CISST_CMN_THROW_DOES_ABORT defined)");
    cmnLog::Flush();
    std::abort();
#else
    throw except;
#endif // CISST_CMN_THROW_DOES_ABORT
}


//@{
[[noreturn]] inline void cmnThrow(const std::string & message,
                                  spdlog::level::level_enum level = spdlog::level::err) CISST_THROW(std::runtime_error) {
    cmnThrow(std::runtime_error(message), level);
}

[[noreturn]] inline void cmnThrow(const char * message,
                                  spdlog::level::level_enum level = spdlog::level::err) CISST_THROW(std::runtime_error) {
    cmnThrow(std::runtime_error(std::string(message)), level);
}
//@}


#endif // _cmnThrow_h

