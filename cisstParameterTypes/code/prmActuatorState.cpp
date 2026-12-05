// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki
// Created on: 2008-09-14
//
// Copyright (c) 2008-2024 Johns Hopkins University

#include <cisstParameterTypes/prmActuatorState.h>


prmActuatorState::prmActuatorState(size_type size)
{
    SetSize(size);
}

void prmActuatorState::ToStream(std::ostream & outputStream) const
{
    outputStream << "Position: "            << this->PositionMember
                 << "\nVelocity : "		    << this->VelocityMember
                 << "\nInMotion: "		    << this->InMotionMember
                 << "\nMotorOff: "          << this->MotorOffMember
                 << "\nSoftFwdLimitHit: "	<< this->SoftFwdLimitHitMember
                 << "\nSoftRevLimitHit: "	<< this->SoftRevLimitHitMember
                 << "\nHardFwdLimitHit: "	<< this->HardFwdLimitHitMember
                 << "\nHardRevLimitHit: "	<< this->HardRevLimitHitMember
                 << "\nHomeSwitchOn: "	    << this->HomeSwitchOnMember
                 << "\nEStopON: "			<< this->EStopONMember
                 <<"\nIsHomed: "            << this->IsHomedMember;
}

void prmActuatorState::SetSize(size_type size){

    PositionMember.SetSize(size);
    VelocityMember.SetSize(size);
    InMotionMember.SetSize(size);
    MotorOffMember.SetSize(size);
    SoftFwdLimitHitMember.SetSize(size);
    SoftRevLimitHitMember.SetSize(size);
    HardFwdLimitHitMember.SetSize(size);
    HardRevLimitHitMember.SetSize(size);
    HomeSwitchOnMember.SetSize(size);
    IsHomedMember.SetSize(size);
}

void prmActuatorState::SerializeRaw(std::ostream & outputStream) const
{
    BaseType::SerializeRaw(outputStream);
    PositionMember.SerializeRaw(outputStream);
    VelocityMember.SerializeRaw(outputStream);
    InMotionMember.SerializeRaw(outputStream);
    MotorOffMember.SerializeRaw(outputStream);
    SoftFwdLimitHitMember.SerializeRaw(outputStream);
    SoftRevLimitHitMember.SerializeRaw(outputStream);
    HardFwdLimitHitMember.SerializeRaw(outputStream);
    HardRevLimitHitMember.SerializeRaw(outputStream);
    HomeSwitchOnMember.SerializeRaw(outputStream);
    IsHomedMember.SerializeRaw(outputStream);
    cmnSerializeRaw(outputStream,EStopONMember);
}

void prmActuatorState::DeSerializeRaw(std::istream & inputStream)
{
    BaseType::DeSerializeRaw(inputStream);
    PositionMember.DeSerializeRaw(inputStream);
    VelocityMember.DeSerializeRaw(inputStream);
    InMotionMember.DeSerializeRaw(inputStream);
    MotorOffMember.DeSerializeRaw(inputStream);
    SoftFwdLimitHitMember.DeSerializeRaw(inputStream);
    SoftRevLimitHitMember.DeSerializeRaw(inputStream);
    HardFwdLimitHitMember.DeSerializeRaw(inputStream);
    HardRevLimitHitMember.DeSerializeRaw(inputStream);
    HomeSwitchOnMember.DeSerializeRaw(inputStream);
    IsHomedMember.DeSerializeRaw(inputStream);
    cmnDeSerializeRaw(inputStream,EStopONMember);
}
