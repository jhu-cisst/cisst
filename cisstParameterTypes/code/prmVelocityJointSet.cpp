// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisstParameterTypes/prmVelocityJointSet.h>

prmVelocityJointSet::~prmVelocityJointSet()
{
}

void prmVelocityJointSet::SetSize(size_type size)
{
    MaskMember.SetSize(size);
    GuardMember.SetSize(size);
    GoalMember.SetSize(size);
    AccelerationMember.SetSize(size);
    DecelerationMember.SetSize(size);

}

void prmVelocityJointSet::SerializeRaw(std::ostream & outputStream) const
{
    BaseType::SerializeRaw(outputStream);

    MaskMember.SerializeRaw(outputStream);
    GuardMember.SerializeRaw(outputStream);
    GoalMember.SerializeRaw(outputStream);
    AccelerationMember.SerializeRaw(outputStream);
    DecelerationMember.SerializeRaw(outputStream);
    cmnSerializeRaw(outputStream,IsPositionGuardedMember);

}

void prmVelocityJointSet::DeSerializeRaw(std::istream & inputStream)
{
    BaseType::DeSerializeRaw(inputStream);
    MaskMember.DeSerializeRaw(inputStream);
    GuardMember.DeSerializeRaw(inputStream);
    GoalMember.DeSerializeRaw(inputStream);
    AccelerationMember.DeSerializeRaw(inputStream);
    DecelerationMember.DeSerializeRaw(inputStream);
    cmnDeSerializeRaw(inputStream,IsPositionGuardedMember);

}
