// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-08-11
//
// Copyright (c) 2005-2007 Johns Hopkins University

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnRegisteredObject.h>
#include <cisstCommon/cmnClassServices.h>

std::string cmnRegisteredObject::HumanReadable(void) const
{
    return Services()->GetName();
}

const std::shared_ptr<spdlog::logger> & cmnRegisteredObject::Logger(void) const
{
    return this->Services()->Logger();
}
