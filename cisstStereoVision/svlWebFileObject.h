// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009-11-04
//
// Copyright (c) 2005-2009 Johns Hopkins University

#ifndef _svlWebFileObject_h
#define _svlWebFileObject_h

#include <cisstCommon.h>
#include <cisstOSAbstraction/osaCriticalSection.h>
#include <cisstStereoVision/svlWebObjectBase.h>

#include <string>

// Always the last cisst include
#include <cisstCommon/cmnExport.h>


class svlWebFileObject : public svlWebObjectBase
{
friend class svlWebPublisher;

private:
    svlWebFileObject(const std::string & name);
    virtual ~svlWebFileObject();
    virtual svlWebFileObject* clone() const;
    
    bool PrepareContents();
    virtual void Read(char*& data, int& datasize);
    
    int FileSize;
    char* Buffer;
    int BufferSize;
};

#endif // _svlWebFileObject_h

