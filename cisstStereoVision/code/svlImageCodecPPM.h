// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ben Mitchell
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

// Original code courtesy of Ben Mitchell.

#ifndef _svlImageCodecPPM_h
#define _svlImageCodecPPM_h

#include <cisstStereoVision/svlImageIO.h>


class svlImageCodecPPM : public svlImageCodecBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

public:
    svlImageCodecPPM();
    virtual ~svlImageCodecPPM();

    virtual int ReadDimensions(const std::string &filename, unsigned int &width, unsigned int &height);
    virtual int ReadDimensions(std::istream &stream, unsigned int &width, unsigned int &height);
    virtual int ReadDimensions(const unsigned char *buffer, const size_t buffersize, unsigned int &width, unsigned int &height);

    virtual int Read(svlSampleImage &image, const unsigned int videoch, const std::string &filename, bool noresize = false);
    virtual int Read(svlSampleImage &image, const unsigned int videoch, std::istream &stream, bool noresize = false);
    virtual int Read(svlSampleImage &image, const unsigned int videoch, const unsigned char *buffer, const size_t buffersize, bool noresize = false);

    virtual int Write(const svlSampleImage &image, const unsigned int videoch, const std::string &filename, const int compression = -1);
    virtual int Write(const svlSampleImage &image, const unsigned int videoch, std::ostream &stream, const int compression = -1);
    virtual int Write(const svlSampleImage &image, const unsigned int videoch, std::ostream &stream, const std::string &codec, const int compression = -1);
    virtual int Write(const svlSampleImage &image, const unsigned int videoch, unsigned char *buffer, size_t &buffersize, const int compression = -1);
    virtual int Write(const svlSampleImage &image, const unsigned int videoch, unsigned char *buffer, size_t &buffersize, const std::string &codec, const int compression = -1);

protected:
    unsigned char* ppmBuffer;
    unsigned int ppmBufferSize;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlImageCodecPPM)

#endif // _svlImageCodecPPM_h

