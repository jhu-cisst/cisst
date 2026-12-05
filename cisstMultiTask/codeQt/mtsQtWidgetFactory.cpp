// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda, Anton Deguet
// Created on: 2011-11-11
//
// Copyright (c) 2011 Johns Hopkins University

#include <cisstMultiTask/mtsQtWidgetFactory.h>
#include <cisstCommon/cmnLogger.h>

#include <iostream>


mtsQtWidgetFactory::WidgetReadCreator::WidgetReadCreator(const std::type_info * type,
                                                         mtsQtWidgetFactory::WidgetReadCreatorFunction function)
{
    // todo: check that this type is not already defined, maybe allow to override?
    mtsQtWidgetFactory::GetWidgetReadCreators()[type] = function;
}


mtsQtWidgetFactory::WidgetWriteCreator::WidgetWriteCreator(const std::type_info * type,
                                                           mtsQtWidgetFactory::WidgetWriteCreatorFunction function)
{
    mtsQtWidgetFactory::GetWidgetWriteCreators()[type] = function;
}


mtsQtWidgetGenericObjectRead * mtsQtWidgetFactory::CreateWidgetRead(const std::type_info * type)
{
    WidgetReadCreatorMap::const_iterator creator = GetWidgetReadCreators().find(type);
    if (creator != GetWidgetReadCreators().end()) {
        return (creator->second)();
    }
    CMN_LOG_INIT_WARNING << "Class mtsQtWidgetFactory: CreateWidgetRead: can't find creator for type \"" << type->name() << "\"" << std::endl;
    return 0;
}


mtsQtWidgetGenericObjectWrite * mtsQtWidgetFactory::CreateWidgetWrite(const std::type_info * type)
{
    WidgetWriteCreatorMap::const_iterator creator = GetWidgetWriteCreators().find(type);
    if (creator != GetWidgetWriteCreators().end()) {
        return (creator->second)();
    }
    CMN_LOG_INIT_WARNING << "Class mtsQtWidgetFactory: CreateWidgetRead: can't find creator for type " << type << " (" << type->name() << ")" << std::endl;
    return 0;
}


mtsQtWidgetFactory::WidgetReadCreatorMap & mtsQtWidgetFactory::GetWidgetReadCreators(void)
{
    static WidgetReadCreatorMap mapInstance;
    return mapInstance;
}


mtsQtWidgetFactory::WidgetWriteCreatorMap & mtsQtWidgetFactory::GetWidgetWriteCreators(void)
{
    static WidgetWriteCreatorMap mapInstance;
    return mapInstance;
}
