// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlSampleText_h
#define _svlSampleText_h

#include <cisstStereoVision/svlSample.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlSampleText : public svlSample
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlSampleText();
    svlSampleText(const svlSampleText & other);
    svlSampleText & operator= (const svlSampleText & other);

    svlSample* GetNewInstance() const;
    svlStreamType GetType() const;
    int SetSize(const svlSample* sample);
    int SetSize(const svlSample& sample);
    int CopyOf(const svlSample* sample);
    int CopyOf(const svlSample& sample);
    bool IsInitialized() const;
    unsigned char* GetUCharPointer();
    const unsigned char* GetUCharPointer() const;
    unsigned int GetDataSize() const;
    void SerializeRaw(std::ostream & outputStream) const;
    void DeSerializeRaw(std::istream & inputStream);

    svlSampleText(const std::string & text);
    void SetText(const std::string & text);
    std::string & GetStringRef();
    const std::string & GetStringRef() const;
    char* GetCharPointer();
    const char* GetCharPointer() const;
    unsigned int GetSize() const;
    unsigned int GetLength() const;

protected:
    std::string String;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleText)

#endif // _svlSampleText_h

