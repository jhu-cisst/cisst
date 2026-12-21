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

void prmVelocityJointSet::SerializeBinary(std::ostream & outputStream) const
{
    BaseType::SerializeBinary(outputStream);

    cmnData<Eigen::ArrayX<bool>>::SerializeBinary(MaskMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(GuardMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(GoalMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(AccelerationMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(DecelerationMember, outputStream);
    cmnData<decltype(IsPositionGuardedMember)>::SerializeBinary(IsPositionGuardedMember, outputStream);
}

void prmVelocityJointSet::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);

    cmnData<Eigen::ArrayX<bool>>::DeSerializeBinary(MaskMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(GuardMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(GoalMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(AccelerationMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(DecelerationMember, inputStream, localFormat, remoteFormat);
    cmnData<decltype(IsPositionGuardedMember)>::DeSerializeBinary(IsPositionGuardedMember, inputStream, localFormat, remoteFormat);
}
