// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#include <cisstStereoVision/svlStreamManager.h>
#include "svlImageCodecInitializer.h"

#include "svlImageCodecBMP.h"
#include "svlImageCodecPPM.h"

#if CISST_SVL_HAS_JPEG
#include "svlImageCodecJPEG.h"
#endif // CISST_SVL_HAS_JPEG

#if CISST_SVL_HAS_PNG
#include "svlImageCodecPNG.h"
#endif // CISST_SVL_HAS_PNG


void svlInitializeImageCodecs()
{
#ifdef _svlImageCodecBMP_h
    SVL_INITIALIZE(svlImageCodecBMP);
#endif // _svlImageCodecBMP_h

#ifdef _svlImageCodecPPM_h
    SVL_INITIALIZE(svlImageCodecPPM);
#endif // _svlImageCodecPPM_h

#ifdef _svlImageCodecJPEG_h
    SVL_INITIALIZE(svlImageCodecJPEG);
#endif // _svlImageCodecJPEG_h

#ifdef _svlImageCodecPNG_h
    SVL_INITIALIZE(svlImageCodecPNG);
#endif // _svlImageCodecPNG_h

    // Create svlImageIO singleton object
    svlImageIO::GetInstance();
}

