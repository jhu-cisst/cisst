// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs P. Vagvolgyi
// Created on: 2011-06-15
//
// Copyright (c) 2011 Johns Hopkins University

#include <cisstStereoVision/svlQtObjectFactory.h>

#include <cisstCommon/cmnGenericObject.h>
#include <cisstOSAbstraction/osaCriticalSection.h>

#include "winQt4OpenGL.h"
#include <cisstStereoVision/svlQtWidgetFileOpen.h>
#include <cisstStereoVision/svlQtWidgetFramerate.h>
#include <cisstStereoVision/svlQtWidgetVideoEncoder.h>
#include <cisstStereoVision/svlQtWidgetVidCapSrcImageProperties.h>


/********************************/
/*** svlQtObjectFactory class ***/
/********************************/

void svlQtObjectFactory::Init()
{
    GetInstance();
}

cmnGenericObject* svlQtObjectFactory::Create(const std::string & classname)
{
    svlQtObjectFactory* instance = GetInstance();
    cmnGenericObject* obj = 0;

    instance->CS->Enter();
        instance->ClassName = classname;
        QMetaObject::invokeMethod(instance, "QSlotCreate", Qt::BlockingQueuedConnection);
        obj = instance->Object;
        instance->Object = 0;
    instance->CS->Leave();

    return obj;
}

void svlQtObjectFactory::Delete(cmnGenericObject* obj)
{
    svlQtObjectFactory* instance = GetInstance();

    instance->CS->Enter();
        instance->Object = obj;
        QMetaObject::invokeMethod(instance, "QSlotDelete", Qt::BlockingQueuedConnection);
    instance->CS->Leave();
}

void svlQtObjectFactory::QSlotCreate()
{
    Object = cmnClassRegister::Create(ClassName);
    CMN_LOG_INIT_DEBUG << "svlQtObjectFactory::Create(\"" << ClassName << "\") executed" << std::endl;
}

void svlQtObjectFactory::QSlotDelete()
{
    delete Object;
    Object = 0;
    CMN_LOG_INIT_DEBUG << "svlQtObjectFactory::Delete() executed" << std::endl;
}

svlQtObjectFactory* svlQtObjectFactory::GetInstance()
{
    static svlQtObjectFactory instance;
    return &instance;
}

svlQtObjectFactory::svlQtObjectFactory() :
    QObject(),
    Object(0)
{
    CS = new osaCriticalSection;

    // Create prototypes of supported classes
    svlWindowManagerQt4OpenGL::ClassServices();
    svlQtWidgetFileOpen::ClassServices();
    svlQtWidgetFramerate::ClassServices();
    svlQtWidgetVideoEncoder::ClassServices();
    svlQtWidgetVidCapSrcImageProperties::ClassServices();
}

svlQtObjectFactory::~svlQtObjectFactory()
{
    delete CS;
}

