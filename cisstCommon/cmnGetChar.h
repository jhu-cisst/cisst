// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Balazs Vagvolgyi
// Created on: 2009-03-26
//
// Copyright (c) 2009-2014 Johns Hopkins University

#pragma once

#ifndef _cmnGetChar_h
#define _cmnGetChar_h

#include <cisstCommon/cmnPortability.h>

// Always the last cisst include
#include <cisstCommon/cmnExport.h>

// forward declaration for internal data
#if (CISST_OS != CISST_WINDOWS)
struct cmnGetCharEnvironmentInternals;
#endif

/*! Class used to setup a non blocking terminal used to get characters
  without any flushing, i.e. carriage return or new line */
class CISST_EXPORT cmnGetCharEnvironment
{
    /*! Internals that are OS-dependent */
#if (CISST_OS != CISST_WINDOWS)
    cmnGetCharEnvironmentInternals * Internals;
#endif

    /*! Keep a flag status to make sure the environment is activated only once */
    bool Activated;

 public:

    cmnGetCharEnvironment(void);
    ~cmnGetCharEnvironment(void);

    /*! Activate non blocking */
    bool Activate(void);

    /*! De-activate non blocking, i.e. restore original terminal settings */
    bool DeActivate(void);

    /*! Get a single character without having to type "return" */
    int GetChar(void);
};

/*! Global function to get a single character without having to type
  "return".  This function creates and activates a
  cmnGetCharEnvironment and deletes it at each call.  If you need to
  get multiple characters you should probably use the
  cmnGetCharEnvironment class. */
int CISST_EXPORT cmnGetChar(void);


#endif // _cmnGetChar_h

