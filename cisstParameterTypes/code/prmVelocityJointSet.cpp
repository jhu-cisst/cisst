// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisstParameterTypes/prmVelocityJointSet.h>

#include <cisstCommon/cmnDataFunctionsEigen.h>

prmVelocityJointSet::~prmVelocityJointSet() {}

void prmVelocityJointSet::SetSize(size_type size)
{
    MaskMember.resize(size);
    GuardMember.resize(size);
    GoalMember.resize(size);
    AccelerationMember.resize(size);
    DecelerationMember.resize(size);
}

void prmVelocityJointSet::SerializeRaw(std::ostream & outputStream) const
{
    BaseType::SerializeRaw(outputStream);

    cmnData<Eigen::ArrayX<bool>>::SerializeBinary(MaskMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(GuardMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(GoalMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(AccelerationMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(DecelerationMember, outputStream);
    cmnSerializeRaw(outputStream, IsPositionGuardedMember);
}

void prmVelocityJointSet::DeSerializeRaw(std::istream & inputStream)
{
    BaseType::DeSerializeRaw(inputStream);

    cmnDataFormat format;
    cmnData<Eigen::ArrayX<bool>>::DeSerializeBinary(MaskMember, inputStream, format, format);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(GuardMember, inputStream, format, format);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(GoalMember, inputStream, format, format);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(AccelerationMember, inputStream, format, format);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(DecelerationMember, inputStream, format, format);
    cmnDeSerializeRaw(inputStream,IsPositionGuardedMember);
}
