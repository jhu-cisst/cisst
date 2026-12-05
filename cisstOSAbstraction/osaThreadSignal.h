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

#include <condition_variable>
#include <mutex>
#include <thread>

// Always include last
#include <cisstOSAbstraction/osaExport.h>

// BB: Could be replaced by binary semaphore in C++20

class CISST_EXPORT osaThreadSignal
{
public:
    bool Wait();
    bool Wait(double timeoutInSec);
    void Raise();

    // Must be called after Raise, or subsequent Wait()'s will return immediately
    void Clear();

    bool raised() const;

    // When Wait is called from the specified thread, the pre/post callbacks will be invoked
    // before/after the wait respectively. This is not thread-safe.
    static void SetWaitCallbacks(const std::thread::id& thread_id, void (*pre)(void), void (*post)(void));

    /*! Print to stream */
    void ToStream(std::ostream & outputStream) const;

private:
    std::condition_variable cond;

    mutable std::mutex state_mutex;
    bool state = false;

    inline static std::thread::id callback_thread_id;
    inline static void (*pre_wait_callback)(void) = nullptr;
    inline static void (*post_wait_callback)(void) = nullptr;
};

inline
std::ostream& operator<< (std::ostream& output,
                          const osaThreadSignal& signal) {
    signal.ToStream(output);
    return output;
}

#endif // _osaThreadSignal_h

