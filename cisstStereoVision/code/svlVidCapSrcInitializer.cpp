// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#include <cisstStereoVision/svlTypes.h>
#include "svlVidCapSrcInitializer.h"

#if CISST_SVL_HAS_SVS
#include "svlVidCapSrcSVS.h"
#endif // CISST_SVL_HAS_SVS

// See header for details:
//#if CISST_SVL_HAS_DIRECTSHOW
//#include "svlVidCapSrcDirectShow.h"
//#endif // CISST_SVL_HAS_DIRECTSHOW

#if CISST_SVL_HAS_VIDEO4LINUX2
#include "svlVidCapSrcV4L2.h"
#endif // CISST_SVL_HAS_VIDEO4LINUX2

#if CISST_SVL_HAS_DC1394
#include "svlVidCapSrcDC1394.h"
#endif // CISST_SVL_HAS_DC1394

#if CISST_SVL_HAS_OPENCV && (CISST_OS != CISST_WINDOWS)
#include "svlVidCapSrcOpenCV.h"
#endif // CISST_SVL_HAS_OPENCV AND NOT CISST_WINDOWS

// See header for details:
//#if CISST_SVL_HAS_MIL
//#include "svlVidCapSrcMIL.h"
//#endif // CISST_SVL_HAS_MIL

// See header for details:
#if CISST_SVL_HAS_BM_DECKLINK
#include "svlVidCapSrcBMD.h"
#endif // CISST_SVL_HAS_BM_DECKLINK

void svlInitializeVideoCapture()
{
#ifdef _svlVidCapSrcMIL_h
    svlVidCapSrcMIL::GetInstance();
#endif // _svlVidCapSrcMIL_h

#ifdef _svlVidCapSrcDirectShow_h
    SVL_INITIALIZE(svlVidCapSrcDirectShow);
#endif // _svlVidCapSrcDirectShow_h

#ifdef _svlVidCapSrcSVS_h
    SVL_INITIALIZE(svlVidCapSrcSVS);
#endif // _svlVidCapSrcSVS_h

#ifdef _svlVidCapSrcV4L2_h
    SVL_INITIALIZE(svlVidCapSrcV4L2);
#endif // _svlVidCapSrcV4L2_h

#ifdef _svlVidCapSrcOpenCV_h
    SVL_INITIALIZE(svlVidCapSrcOpenCV);
#endif // _svlVidCapSrcOpenCV_h

#ifdef _svlVidCapSrcDC1394_h
    SVL_INITIALIZE(svlVidCapSrcDC1394);
#endif // _svlVidCapSrcDC1394_h4

#ifdef _svlVidCapSrcBMD_h
    SVL_INITIALIZE(svlVidCapSrcBMD);
#endif // _svlVidCapSrcBMD_h
}

