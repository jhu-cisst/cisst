// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008-2022 Johns Hopkins University

#include <cisstCommon/cmnDataFormat.h>
#include <cisstCommon/cmnDataFunctionsEigen.h>
#include <cisstParameterTypes/prmVelocityCartesianSet.h>

prmVelocityCartesianSet::~prmVelocityCartesianSet() {}

void prmVelocityCartesianSet::SerializeRaw(std::ostream & outputStream) const
{
    BaseType::SerializeRaw(outputStream);
    cmnData<Eigen::Vector3d>::SerializeBinary(Velocity, outputStream);
    cmnData<Eigen::Vector3d>::SerializeBinary(VelocityAngular, outputStream);
    cmnData<Eigen::Vector3d>::SerializeBinary(Acceleration, outputStream);
    cmnData<Eigen::Vector3d>::SerializeBinary(AccelerationAngular, outputStream);
    cmnData<Eigen::Array<bool, 6, 1>>::SerializeBinary(Mask, outputStream);
}

void prmVelocityCartesianSet::DeSerializeRaw(std::istream & inputStream)
{
    BaseType::DeSerializeRaw(inputStream);
    cmnDataFormat format;
    cmnData<Eigen::Vector3d>::DeSerializeBinary(Velocity, inputStream, format, format);
    cmnData<Eigen::Vector3d>::DeSerializeBinary(VelocityAngular, inputStream, format, format);
    cmnData<Eigen::Vector3d>::DeSerializeBinary(Acceleration, inputStream, format, format);
    cmnData<Eigen::Vector3d>::DeSerializeBinary(AccelerationAngular, inputStream, format, format);
    cmnData<Eigen::Array<bool, 6, 1>>::DeSerializeBinary(Mask, inputStream, format, format);
}
