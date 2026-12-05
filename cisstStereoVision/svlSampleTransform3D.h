// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlSampleTransform3D_h
#define _svlSampleTransform3D_h

#include <cisstStereoVision/svlSample.h>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlSampleTransform3D : public svlSample
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    svlSampleTransform3D();
    svlSampleTransform3D(const svlSampleTransform3D & other);
    svlSampleTransform3D & operator= (const svlSampleTransform3D & other);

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

    svlSampleTransform3D(const vct4x4 & matrix);
    svlSampleTransform3D(const vctFrm4x4 & frame);
    svlSampleTransform3D(const vctRot3 & rotation, const vct3 & translation);
    vct4x4 & GetMatrixRef();
    const vct4x4 & GetMatrixRef() const;
    vctFrm4x4 GetFrame() const;
    vctRot3 GetRotation() const;
    vct3 GetTranslation() const;
    double* GetDoublePointer();
    const double* GetDoublePointer() const;
    void Identity();

protected:
    vct4x4 Matrix;
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlSampleTransform3D)

#endif // _svlSampleTransform3D_h

