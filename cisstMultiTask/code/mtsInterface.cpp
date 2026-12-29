// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet, Min Yang Jung
// Created on: 2008-11-13
//
// Copyright (c) 2008-2014 Johns Hopkins University

#include <cisstMultiTask/mtsInterface.h>
#include <cisstMultiTask/mtsComponent.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>


static const std::string mtsInterfaceNoComponentName = "NoName";


mtsInterface::mtsInterface(const std::string & interfaceName,
                           mtsComponent * component):
    Name(interfaceName),
    Component(component)
{
    Initialize();
}


void mtsInterface::Initialize(void)
{
}


mtsInterface::~mtsInterface()
{
}


const std::string & mtsInterface::GetName(void) const
{
    return this->Name;
}


const std::string mtsInterface::GetFullName(void) const
{
    if (this->Component) {
        return this->Component->GetName() + ":" + this->GetName();
    }
    return "[no component]:" + this->GetName();
}


const mtsComponent *  mtsInterface::GetComponent(void) const
{
    return this->Component;
}


const std::string & mtsInterface::GetComponentName(void) const
{
    // This shouldn't happen
    if (!Component) {
        return mtsInterfaceNoComponentName;
    }
    return Component->GetName();
}


void mtsInterface::AddTag(const std::string & tag)
{
    if (mtsManagerLocal::GetInstance()->IsValidInterfaceTag(tag)) {
        this->mTags.insert(tag);
    } else {
        this->Logger()->error("AddTag: {} is not a valid interface tag. Use mtsManagerLocal::AddValidInterfaceTag to register it.",
                              tag);
    }
}


const std::set<std::string> & mtsInterface::GetTags(void) const
{
    return this->mTags;
}


const std::shared_ptr<spdlog::logger> & mtsInterface::Logger(void) const
{
    if (this->Component) {
        return this->Component->Logger();
    }
    return cmnRegisteredObject::Logger();
}
