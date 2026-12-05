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

// Include cmnUnits to have constants available
#include <cisstCommon/cmnUnits.h>

// Always include last
#include <cisstOSAbstraction/osaExport.h>


/*!
  \brief Define osaSleep

  \ingroup cisstOSAbstraction
 
  Execute a wait or sleep. This is intended for general purpose use; no time
  guarantees are made on any OS.  Within a thread, it is preferable to call
  osaThread::Sleep.  The mtsTask class provides mtsTask::Sleep, which invokes
  osaThread::Sleep.

  On some platforms, osaSleep might block the calling thread and not relinquish
  the processor to other threads. In particular, there are reports that
  calling osaSleep in RTAI may lead to stack overflows.
     
  \param time Time in seconds to sleep */
void CISST_EXPORT osaSleep(double timeInSeconds);


#endif // _osaSleep_h

