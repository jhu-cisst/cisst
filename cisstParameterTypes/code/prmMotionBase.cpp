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


void prmMotionBase::SerializeText(std::ostream & output, char delimiter) const
{
    BaseType::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, BlockingFlagMember, BlendingFactorMember,
                               TimeLimitMember, IsPreemptableMember, IsCoordinatedMember, IsGoalOnlyMember);
}

std::string prmMotionBase::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return BaseType::SerializeDescription(delimiter, prefix)
        + delimiter + name + "BlockingFlag"
        + delimiter + name + "BlendingFactor"
        + delimiter + name + "TimeLimit"
        + delimiter + name + "IsPreemptable"
        + delimiter + name + "IsCoordinated"
        + delimiter + name + "IsGoalOnly";
}

void prmMotionBase::DeSerializeText(std::istream & input, char delimiter)
{
    BaseType::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, BlockingFlagMember, BlendingFactorMember,
                                 TimeLimitMember, IsPreemptableMember, IsCoordinatedMember, IsGoalOnlyMember);
}

void prmMotionBase::SerializeBinary(std::ostream & outputStream) const
{
    BaseType::SerializeBinary(outputStream);
    cmnData<prmBlocking>::SerializeBinary(BlockingFlagMember, outputStream);
    cmnData<decltype(BlendingFactorMember)>::SerializeBinary(BlendingFactorMember, outputStream);
    cmnData<decltype(TimeLimitMember)>::SerializeBinary(TimeLimitMember, outputStream);
    cmnData<decltype(IsPreemptableMember)>::SerializeBinary(IsPreemptableMember, outputStream);
    cmnData<decltype(IsCoordinatedMember)>::SerializeBinary(IsCoordinatedMember, outputStream);
    cmnData<decltype(IsGoalOnlyMember)>::SerializeBinary(IsGoalOnlyMember, outputStream);

}

void prmMotionBase::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<prmBlocking>::DeSerializeBinary(BlockingFlagMember, inputStream, localFormat, remoteFormat);
    cmnData<decltype(BlendingFactorMember)>::DeSerializeBinary(BlendingFactorMember, inputStream, localFormat, remoteFormat);
    cmnData<decltype(TimeLimitMember)>::DeSerializeBinary(TimeLimitMember, inputStream, localFormat, remoteFormat);
    cmnData<decltype(IsPreemptableMember)>::DeSerializeBinary(IsPreemptableMember, inputStream, localFormat, remoteFormat);
    cmnData<decltype(IsCoordinatedMember)>::DeSerializeBinary(IsCoordinatedMember, inputStream, localFormat, remoteFormat);
    cmnData<decltype(IsGoalOnlyMember)>::DeSerializeBinary(IsGoalOnlyMember, inputStream, localFormat, remoteFormat);
}
