// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2011
//
// Copyright (c) 2006-2011 Johns Hopkins University

#ifndef _svlSampleCUDAImageTypes_h
#define _svlSampleCUDAImageTypes_h

#include <cisstStereoVision/svlSampleCUDAImageCustom.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


typedef svlSampleCUDAImageCustom<unsigned char,  1, 1>   svlSampleCUDAImageMono8;
typedef svlSampleCUDAImageCustom<unsigned char,  1, 2>   svlSampleCUDAImageMono8Stereo;
typedef svlSampleCUDAImageCustom<unsigned short, 1, 1>   svlSampleCUDAImageMono16;
typedef svlSampleCUDAImageCustom<unsigned short, 1, 2>   svlSampleCUDAImageMono16Stereo;
typedef svlSampleCUDAImageCustom<unsigned int,   1, 1>   svlSampleCUDAImageMono32;
typedef svlSampleCUDAImageCustom<unsigned int,   1, 2>   svlSampleCUDAImageMono32Stereo;
typedef svlSampleCUDAImageCustom<unsigned char,  3, 1>   svlSampleCUDAImageRGB;
typedef svlSampleCUDAImageCustom<unsigned char,  4, 1>   svlSampleCUDAImageRGBA;
typedef svlSampleCUDAImageCustom<unsigned char,  3, 2>   svlSampleCUDAImageRGBStereo;
typedef svlSampleCUDAImageCustom<unsigned char,  4, 2>   svlSampleCUDAImageRGBAStereo;
typedef svlSampleCUDAImageCustom<float,          3, 1>   svlSampleCUDAImage3DMap;

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageMono8)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageMono8Stereo)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageMono16)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageMono16Stereo)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageMono32)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageMono32Stereo)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageRGB)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageRGBA)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageRGBStereo)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImageRGBAStereo)
CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleCUDAImage3DMap)

#endif // _svlSampleCUDAImageTypes_h

