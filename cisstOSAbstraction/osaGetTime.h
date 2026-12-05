// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Anton Deguet, Min Yang Jung
// Created on: 2004-04-30
//
// Copyright (c) 2004-2008 Johns Hopkins University

/*!
  \file
  \brief Declaration of osaGetTime
 */

#ifndef _osaGetTime_h
#define _osaGetTime_h

#include <cisstOSAbstraction/osaExport.h>
#include <string>

/*! Return the most accurate time available on the system.
  \return A double representing time in seconds
*/
double CISST_EXPORT osaGetTime(void);

#if 0
#include <ctime>  // for struct timeval and other useful functions

struct osaAbsoluteTime {
    long sec;   // seconds
    long nsec;  // nano-seconds
};

void CISST_EXPORT osaGetAbsoluteTime(osaAbsoluteTime & now);
// Note that time can be printed using ctime(now.sec);
#endif

/*! Retrieve the current local date and time. */
void CISST_EXPORT osaGetDateTimeString(std::string & str, const char delimiter = '-');
/*! Convert from (epoch) absolute time in seconds to date and time string */
void CISST_EXPORT osaGetDateTimeString(std::string & str, double time, const char delimiter = '-');
/*! Convert from (epoch) absolute time in seconds to date  (y:m:d) string */
void CISST_EXPORT osaGetDateString(std::string & str, double time, const char delimiter = ':');
/*! Convert from (epoch) absolute time in seconds to time  (h:m:s:ms) string */
void CISST_EXPORT osaGetTimeString(std::string & str, double time, const char delimiter = ':');




/*! Retrieve the current local time. */
void CISST_EXPORT osaGetTimeString(std::string & str);

#endif // _osaGetTime_h
