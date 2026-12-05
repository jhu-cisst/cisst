// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisstParameterTypes/prmMotionBase.h>


prmMotionBase::~prmMotionBase()
{
}


void prmMotionBase::SerializeRaw(std::ostream & outputStream) const
{
    BaseType::SerializeRaw(outputStream);
    //! \todo Fix this once serializeRaw is available for BlockingFlagMember
    //this->BlockingFlagMember.SerializeRaw(outputStream);
    //cmnSerializeRaw(outputStream, prmBlocking);
    cmnSerializeRaw(outputStream, BlendingFactorMember);
    cmnSerializeRaw(outputStream, TimeLimitMember);
    cmnSerializeRaw(outputStream, IsPreemptableMember);
    cmnSerializeRaw(outputStream, IsCoordinatedMember);
    cmnSerializeRaw(outputStream, IsGoalOnlyMember);

}

void prmMotionBase::DeSerializeRaw(std::istream & inputStream)
{
    BaseType::DeSerializeRaw(inputStream);
    //! \todo Fix this once serializeRaw is available for BlockingFlagMember
    //this->BlockingFlagMember.DeSerializeRaw(inputStream);
    //cmnDeSerializeRaw(inputStream, prmBlocking);
    cmnDeSerializeRaw(inputStream, BlendingFactorMember);
    cmnDeSerializeRaw(inputStream, TimeLimitMember);
    cmnDeSerializeRaw(inputStream, IsPreemptableMember);
    cmnDeSerializeRaw(inputStream, IsCoordinatedMember);
    cmnDeSerializeRaw(inputStream, IsGoalOnlyMember);
}
