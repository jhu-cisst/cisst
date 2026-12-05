// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2008 Johns Hopkins University

/*!
  \file
  \brief Declaration of osaSleep
 */

#ifndef _osaSleep_h
#define _osaSleep_h

#include <chrono>

// Include cmnUnits to have constants available
#include <cisstCommon/cmnUnits.h>

// Always include last
#include <cisstOSAbstraction/osaExport.h>


/*!
  \brief Define osaSleep

  \ingroup cisstOSAbstraction

  Execute a wait or sleep. This is intended for general purpose use; no time
  guarantees are made on any OS.  If you need high-frequency sleeps for loop
  timing, use osaThreadBuddy instead.

  \param duration_in_seconds Time in seconds to sleep */
void CISST_EXPORT osaSleep(double duration_in_seconds);

/*!
  \brief Overload of osaSleep

  \ingroup cisstOSAbstraction
*/
template<class Rep, class Period>
void osaSleep(const std::chrono::duration<Rep, Period>& sleep_duration) {
    const double seconds = std::chrono::duration<double>(sleep_duration).count();
    osaSleep(seconds);
}

#endif // _osaSleep_h
