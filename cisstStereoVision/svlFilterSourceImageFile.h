// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2006
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlFilterSourceImageFile_h
#define _svlFilterSourceImageFile_h

#include <cisstStereoVision/svlFilterSourceBase.h>
#include <cisstStereoVision/svlFilterSourceImageFileTypes.h>
#include <cisstStereoVision/svlImageIO.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterSourceImageFile : public svlFilterSourceBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    typedef svlFilterSourceImageFileTypes::FileInfo FileInfo;

public:
    svlFilterSourceImageFile();
    svlFilterSourceImageFile(unsigned int channelcount);
    virtual ~svlFilterSourceImageFile();

    int SetChannelCount(unsigned int channelcount);
    int SetFilePath(const std::string & filepathprefix, const std::string & extension, int videoch = SVL_LEFT);
    int SetSequence(unsigned int numberofdigits = 0, unsigned int from = 0, unsigned int to = 0);
    unsigned int GetWidth(unsigned int videoch = SVL_LEFT) const;
    unsigned int GetHeight(unsigned int videoch = SVL_LEFT) const;
    int SetFrame(unsigned int numberofdigits = 0, unsigned int frame = 0);

protected:
    virtual int Initialize(svlSample* &syncOutput);
    virtual int OnStart(unsigned int procCount);
    virtual int Process(svlProcInfo* procInfo, svlSample* &syncOutput);
    virtual int Release();

private:
    svlSampleImage* OutputImage;
    vctDynamicVector<svlImageCodecBase*> ImageCodec;
    vctDynamicVector<std::string> FilePathPrefix;
    vctDynamicVector<std::string> Extension;
    vctDynamicVector<std::string> FilePath;
    unsigned int NumberOfDigits;
    unsigned int From;
    unsigned int To;
    unsigned int FileCounter;
    bool StopLoop;
    bool FrameSet;

    int BuildFilePath(int videoch, unsigned int framecounter = 0);

protected:
    virtual void CreateInterfaces();
    virtual void SetChannelsCommand(const int & channels);
    virtual void SetFileCommand(const FileInfo & fileinfo);
    virtual void GetChannelsCommand(int & channels) const;
    virtual void GetFileCommand(FileInfo & fileinfo) const;
    virtual void GetDimensionsLCommand(vctInt2 & dimensions) const;
    virtual void GetDimensionsRCommand(vctInt2 & dimensions) const;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterSourceImageFile)

#endif // _svlFilterSourceImageFile_h
