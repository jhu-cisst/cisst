// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-04-10
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisstParameterTypes/prmVelocityJointGet.h>

prmVelocityJointGet::~prmVelocityJointGet()
{
}

void prmVelocityJointGet::SetSize(size_type size)
{
    VelocityMember.SetSize(size);
}

void prmVelocityJointGet::ToStream(std::ostream & outputStream) const
{
    BaseType::ToStream(outputStream);
    outputStream << " Velocity: " << this->VelocityMember;
}

void prmVelocityJointGet::ToStreamRaw(std::ostream & outputStream, const char delimiter,
                                      bool headerOnly, const std::string & headerPrefix) const
{
    BaseType::ToStreamRaw(outputStream, delimiter, headerOnly, headerPrefix);
    outputStream << delimiter;
    this->VelocityMember.ToStreamRaw(outputStream, delimiter, headerOnly, headerPrefix);
}

void prmVelocityJointGet::SerializeRaw(std::ostream & outputStream) const 
{
    BaseType::SerializeRaw(outputStream);
    this->VelocityMember.SerializeRaw(outputStream);
}

void prmVelocityJointGet::DeSerializeRaw(std::istream & inputStream) 
{
    BaseType::DeSerializeRaw(inputStream);
    this->VelocityMember.DeSerializeRaw(inputStream);
}
