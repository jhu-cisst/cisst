// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008-2022 Johns Hopkins University

#include <cisstParameterTypes/prmVelocityCartesianSet.h>

prmVelocityCartesianSet::~prmVelocityCartesianSet()
{
}

void prmVelocityCartesianSet::SerializeRaw(std::ostream & outputStream) const
{
    BaseType::SerializeRaw(outputStream);
    Velocity.SerializeRaw(outputStream);
    VelocityAngular.SerializeRaw(outputStream);
    Acceleration.SerializeRaw(outputStream);
    AccelerationAngular.SerializeRaw(outputStream);
    Mask.SerializeRaw(outputStream);
}

void prmVelocityCartesianSet::DeSerializeRaw(std::istream & inputStream)
{
    BaseType::DeSerializeRaw(inputStream);
    Velocity.DeSerializeRaw(inputStream);
    VelocityAngular.DeSerializeRaw(inputStream);
    Acceleration.DeSerializeRaw(inputStream);
    AccelerationAngular.DeSerializeRaw(inputStream);
    Mask.DeSerializeRaw(inputStream);
}
