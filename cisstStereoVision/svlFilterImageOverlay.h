// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#ifndef _svlFilterImageOverlay_h
#define _svlFilterImageOverlay_h

#include <cisstStereoVision/svlFilterBase.h>
#include <cisstStereoVision/svlFilterImageOverlayTypes.h>
#include <cisstStereoVision/svlOverlayObjects.h>
#include <cisstVector/vctFixedSizeVectorTypes.h>
#include <map>

// Always include last!
#include <cisstStereoVision/svlExport.h>


class CISST_EXPORT svlFilterImageOverlay : public svlFilterBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
public:
    typedef svlFilterImageOverlay ThisType;
    typedef svlFilterImageOverlayTypes::ImageTransform ImageTransform;

protected:
    typedef struct _TransformInternal {
        vct3x3           frame;
        double           timestamp;
        osaThreadSignal* signal;
    } TransformInternal;

    typedef std::map<svlFilterInput*, svlSample*> _SampleCacheMap;
    typedef std::map<int, TransformInternal> _TransformCacheMap;

public:
    svlFilterImageOverlay();
    virtual ~svlFilterImageOverlay();

    int AddInputImage(const std::string &name);
    int AddInputMatrix(const std::string &name);
    int AddInputTargets(const std::string &name);
    int AddInputBlobs(const std::string &name);
    int AddInputText(const std::string &name);
    void AddOverlay(svlOverlay & overlay);
    int AddQueuedItems();

    int RemoveOverlay(svlOverlay & overlay);
    int RemoveAndDeleteOverlay(svlOverlay* overlay);

    void SetEnableInputSync(bool enabled);
    bool GetEnableInputSync() const;
    void SetEnableTransformSync(bool enabled);
    bool GetEnableTransformSync() const;

protected:
    virtual int Initialize(svlSample* syncInput, svlSample* &syncOutput);
    virtual int Process(svlProcInfo* procInfo, svlSample* syncInput, svlSample* &syncOutput);
    virtual void OnStop();

protected:
    virtual void CreateInterfaces();
public:
    virtual void SetTransform(const ThisType::ImageTransform & transform);
    virtual void SetTransforms(const vctDynamicVector<ThisType::ImageTransform> & transforms);

private:
    svlOverlay* FirstOverlay;
    svlOverlay* LastOverlay;
    _SampleCacheMap SampleCache;
    _TransformCacheMap TransformCache;

    osaCriticalSection CS;
    osaCriticalSection TransformCS;

    unsigned int ImageInputsToAddUsed;
    unsigned int MatrixInputsToAddUsed;
    unsigned int TargetInputsToAddUsed;
    unsigned int BlobInputsToAddUsed;
    unsigned int TextInputsToAddUsed;
    unsigned int OverlaysToAddUsed;
    vctDynamicVector<std::string> ImageInputsToAdd;
    vctDynamicVector<std::string> MatrixInputsToAdd;
    vctDynamicVector<std::string> TargetInputsToAdd;
    vctDynamicVector<std::string> BlobInputsToAdd;
    vctDynamicVector<std::string> TextInputsToAdd;
    vctDynamicVector<svlOverlay*> OverlaysToAdd;

    bool EnableInputSync;
    bool EnableTransformSync;

    bool IsInputAlreadyQueued(const std::string &name);
    void AddQueuedItemsInternal();
    void RemoveOverlayInternal(svlOverlay* overlay);
    void RemoveAndDeleteOverlayInternal(svlOverlay* overlay);
};

CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT(svlFilterImageOverlay);

#endif // _svlFilterImageOverlay_h

