// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Balazs Vagvolgyi, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2012 Johns Hopkins University

/*!
  \file
  \brief Declaration of osaThreadSignal
  \ingroup cisstOSAbstraction
 */

#ifndef _osaThreadSignal_h
#define _osaThreadSignal_h

#include <cisstCommon/cmnPortability.h>

// Always include last
#include <cisstOSAbstraction/osaExport.h>

class osaThreadId;

/* forward declaration for OS dependent internals */
struct osaThreadSignalInternals;

class CISST_EXPORT osaThreadSignal
{
public:
    osaThreadSignal();
    ~osaThreadSignal();

    void Wait(void);
    bool Wait(double timeoutInSec);
    void Raise(void);

    static void SetWaitCallbacks(const osaThreadId &threadId, void (*pre)(void), void (*post)(void));

    /*! Print to stream */
    void ToStream(std::ostream & outputStream) const;

private:
    /*! Internals that are OS-dependent in some way */
    osaThreadSignalInternals * Internals;

    static void (*PreCallback)(void);
    static void (*PostCallback)(void);
};

/*! Stream operator for a thread Id, see osaThreadId. */
inline
std::ostream & operator << (std::ostream & output,
                            const osaThreadSignal & threadSignal) {
    threadSignal.ToStream(output);
    return output;
}

#endif // _osaThreadSignal_h

