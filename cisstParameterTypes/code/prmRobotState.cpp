// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2008-09-14
//
// Copyright (c) 2008-2023 Johns Hopkins University

#include <cisstParameterTypes/prmRobotState.h>

#include <cisstCommon/cmnDataFunctionsEigen.h>

prmRobotState::prmRobotState()
{
    CartesianPosition().resize(6);
    CartesianVelocity().resize(6);
    CartesianPositionGoal().resize(6);
    CartesianVelocityGoal().resize(6);
    CartesianVelocityError().resize(6);
    CartesianPositionError().resize(6);
}

prmRobotState::prmRobotState(size_type size)
{
    SetSize(size);
}

std::string prmRobotState::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "JointName: "                   << cmnData<std::vector<std::string>>::HumanReadable(JointNameMember)
                 << "\nJointPosition: "             << JointPositionMember
                 << "\nJointVelocity : "            << JointVelocityMember
                 << "\nJointPositionGoal: "         << JointPositionGoalMember
                 << "\nJointVelocityGoal: "         << JointVelocityGoalMember
                 << "\nJointPositionError: "        << JointPositionErrorMember
                 << "\nJointVelocityError: "        << JointVelocityErrorMember
                 << "\nReferenceFrame: "            << ReferenceFrameMember
                 << "\nMovingFrame: "               << MovingFrameMember
                 << "\nCartesianPosition: "         << CartesianPositionMember
                 << "\nCartesianVelocity : "        << CartesianVelocityMember
                 << "\nCartesianPositionGoal: "     << CartesianPositionGoalMember
                 << "\nCartesianVelocityGoal: "     << CartesianVelocityGoalMember
                 << "\nCartesianVelocityError: "    << CartesianVelocityErrorMember
                 << "\nCartesianPositionError: "    << CartesianPositionErrorMember
                 << "\nEndEffectorFrame: "          << EndEffectorFrameMember.matrix();
    return outputStream.str();
}

void prmRobotState::SetSize(size_type size)
{
    JointNameMember.resize(size);
    JointPositionMember.resize(size);
    JointVelocityMember.resize(size);
    JointPositionGoalMember.resize(size);
    JointVelocityGoalMember.resize(size);
    JointPositionErrorMember.resize(size);
    JointVelocityErrorMember.resize(size);
}

void prmRobotState::SerializeBinary(std::ostream& outputStream) const
{
    BaseType::SerializeBinary(outputStream);

    cmnData<std::vector<std::string>>::SerializeBinary(JointNameMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(JointPositionMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(JointVelocityMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(JointPositionGoalMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(JointVelocityGoalMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(JointPositionErrorMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(JointVelocityErrorMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(CartesianPositionMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(CartesianVelocityMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(CartesianPositionGoalMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(CartesianVelocityGoalMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(CartesianPositionErrorMember, outputStream);
    cmnData<Eigen::VectorXd>::SerializeBinary(CartesianVelocityErrorMember, outputStream);
    cmnData<Eigen::Isometry3d>::SerializeBinary(EndEffectorFrameMember, outputStream);
}

void prmRobotState::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);

    cmnData<std::vector<std::string>>::DeSerializeBinary(JointNameMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(JointPositionMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(JointVelocityMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(JointPositionGoalMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(JointVelocityGoalMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(JointPositionErrorMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(JointVelocityErrorMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(CartesianPositionMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(CartesianVelocityMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(CartesianPositionGoalMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(CartesianVelocityGoalMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(CartesianPositionErrorMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::VectorXd>::DeSerializeBinary(CartesianVelocityErrorMember, inputStream, localFormat, remoteFormat);
    cmnData<Eigen::Isometry3d>::DeSerializeBinary(EndEffectorFrameMember, inputStream, localFormat, remoteFormat);
}

bool prmRobotStateToStateJointMeasured(const prmRobotState& input, prmStateJoint& output)
{
    output.Valid() = input.Valid();
    output.Timestamp() = input.Timestamp();
    output.Name().resize(input.JointName().size());
    std::copy(input.JointName().begin(), input.JointName().end(), output.Name().begin());
    output.Position() = input.JointPosition();
    output.Velocity() = input.JointVelocity();
    return true;
}

bool prmRobotStateToStateJointSetpoint(const prmRobotState& input, prmStateJoint& output)
{
    output.Valid() = input.Valid();
    output.Timestamp() = input.Timestamp();
    output.Name().resize(input.JointName().size());
    std::copy(input.JointName().begin(), input.JointName().end(), output.Name().begin());
    output.Position() = input.JointPositionGoal();
    output.Velocity() = input.JointVelocityGoal();
    return true;
}

bool prmRobotStateToCartesianPositionRxRyMeasured(const prmRobotState& input, prmPositionCartesianGet& output)
{
    if (input.CartesianPosition().size() != 5) {
        return false;
    }

    output.Valid() = true;
    output.Timestamp() = input.Timestamp();
    output.ReferenceFrame() = input.ReferenceFrame();
    output.MovingFrame() = input.MovingFrame();
    output.Position().translation() = input.CartesianPosition().head<3>();

    Eigen::AngleAxisd y_rot(input.CartesianPosition()(4), Eigen::Vector3d::UnitY());
    Eigen::AngleAxisd x_rot(input.CartesianPosition()(3), Eigen::Vector3d::UnitX());
    output.Position() = y_rot * x_rot;
    return true;
}

bool prmRobotStateToCartesianPositionRxRySetpoint(const prmRobotState & input, prmPositionCartesianGet & output)
{
    if (input.CartesianPositionGoal().size() != 5) {
        return false;
    }
    output.Valid() = input.Valid();
    output.Timestamp() = input.Timestamp();
    output.ReferenceFrame() = input.ReferenceFrame();
    output.MovingFrame() = input.MovingFrame();
    output.Position().translation() = input.CartesianPositionGoal().head<3>();

    Eigen::AngleAxisd y_rot(input.CartesianPositionGoal()(4), Eigen::Vector3d::UnitY());
    Eigen::AngleAxisd x_rot(input.CartesianPositionGoal()(3), Eigen::Vector3d::UnitX());
    output.Position() = y_rot * x_rot;
    return true;
}
