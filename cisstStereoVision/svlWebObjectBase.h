// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009-11-04
//
// Copyright (c) 2005-2009 Johns Hopkins University

#ifndef _svlWebObjectBase_h
#define _svlWebObjectBase_h

#include <cisstCommon.h>
#include <cisstOSAbstraction/osaCriticalSection.h>
#include <cisstStereoVision/svlWebPublisher.h>

#include <string>

// Always the last cisst include
#include <cisstCommon/cmnExport.h>


class CISST_EXPORT svlWebObjectBase : public cmnGenericObject
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

friend class svlWebPublisher;

public:
    svlWebObjectBase(const std::string & name);
    virtual ~svlWebObjectBase();
    virtual svlWebObjectBase* clone() const = 0;

    virtual void Read(char*& data, int& datasize);
    virtual void Write(char* data, int datasize);
    virtual void Lock();
    virtual void Unlock();
    const std::string & GetName();
    const std::string & GetContentType();
    bool IsReadable();
    bool IsWritable();
    bool IsTemporary();

protected:
    bool Readable;
    bool Writable;

    void SetContentType(const std::string & content_type);

private:
    svlWebObjectBase();

    osaCriticalSection CS;
    std::string Name;
    std::string ContentType;
    bool Temporary;
};

CMN_DECLARE_SERVICES_INSTANTIATION(svlWebObjectBase)

#endif // _svlWebObjectBase_h

