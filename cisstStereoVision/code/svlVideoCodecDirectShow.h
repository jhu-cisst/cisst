// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlVideoCodecDirectShow_h
#define _svlVideoCodecDirectShow_h

#include <cisstStereoVision/svlVideoIO.h>
#include <cisstStereoVision/svlTypes.h>

#include <dshow.h>
#include <qedit.h>


class svlVideoCodecDirectShow : public svlVideoCodecBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

public:
    svlVideoCodecDirectShow();
    virtual ~svlVideoCodecDirectShow();

    virtual int Open(const std::string &filename, unsigned int &width, unsigned int &height, double &framerate);
    virtual int Create(const std::string &filename, const unsigned int width, const unsigned int height, const double framerate);
    virtual int Close();

    virtual int GetBegPos() const;
    virtual int GetEndPos() const;
    virtual int GetPos() const;
    virtual int SetPos(const int pos);

    virtual svlVideoIO::Compression* GetCompression() const;
    virtual int SetCompression(const svlVideoIO::Compression *compression);
    virtual int DialogCompression();

    virtual int Read(svlProcInfo* procInfo, svlSampleImageBase &image, const unsigned int videoch, const bool noresize = false);
    virtual int Write(svlProcInfo* procInfo, const svlSampleImageBase &image, const unsigned int videoch);

protected:
    void Flip(unsigned char* image);
    void FlipCopy(const unsigned char* source, unsigned char* dest);

    unsigned int Width;
    unsigned int Height;
    int BegPos;
    int EndPos;
    int Pos;
    int KeyFrameEvery;
    bool Writing;
    bool Opened;

    IGraphBuilder *pGraphBuilder;
    IMediaControl *pMediaControl;
    IBaseFilter *pSampleGrabberFilter;
    ISampleGrabber *pSampleGrabber;
    AM_MEDIA_TYPE MediaType;

    bool UpsideDown;
	unsigned char* comprBuffer;
	unsigned int comprBufferSize;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlVideoCodecDirectShow)

#endif // _svlVideoCodecDirectShow_h

