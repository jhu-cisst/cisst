// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlImageCodecJPEG_h
#define _svlImageCodecJPEG_h

#include <cisstStereoVision/svlImageIO.h>


class svlImageCodecJPEG : public svlImageCodecBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

public:
    svlImageCodecJPEG();
    virtual ~svlImageCodecJPEG();

    virtual int ReadDimensions(const std::string &filename, unsigned int &width, unsigned int &height);
    virtual int ReadDimensions(std::istream &stream, unsigned int &width, unsigned int &height);
    virtual int ReadDimensions(const unsigned char *buffer, const size_t buffersize, unsigned int &width, unsigned int &height);

    virtual int Read(svlSampleImage &image, const unsigned int videoch, const std::string &filename, bool noresize = false);
    virtual int Read(svlSampleImage &image, const unsigned int videoch, std::istream &stream, bool noresize = false);
    virtual int Read(svlSampleImage &image, const unsigned int videoch, const unsigned char *buffer, const size_t buffersize, bool noresize = false);

    virtual int Write(const svlSampleImage &image, const unsigned int videoch, const std::string &filename, const int compression = -1);
    virtual int Write(const svlSampleImage &image, const unsigned int videoch, std::ostream &stream, const int compression = -1);
    virtual int Write(const svlSampleImage &image, const unsigned int videoch, unsigned char *buffer, size_t &buffersize, const int compression = -1);

protected:
    unsigned char* jpegBuffer;
    unsigned char* jpegRowBuffer;
    size_t jpegBufferSize;
    size_t jpegRowBufferSize;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlImageCodecJPEG)

#endif // _svlImageCodecJPEG_h

