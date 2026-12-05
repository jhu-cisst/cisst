// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlVidCapSrcInitializer_h
#define _svlVidCapSrcInitializer_h

#include "svlInitializerMacros.h"

// Includes for handling device specific API
// interactions that cannot otherwise be abstracted

#if CISST_SVL_HAS_DIRECTSHOW
#include "svlVidCapSrcDirectShow.h"
#endif // CISST_SVL_HAS_DIRECTSHOW

#if CISST_SVL_HAS_MIL
#include "svlVidCapSrcMIL.h"
#endif // CISST_SVL_HAS_MIL


void svlInitializeVideoCapture();


#endif // _svlVidCapSrcInitializer_h

