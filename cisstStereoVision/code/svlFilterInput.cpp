// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2010
//
// Copyright (c) 2006-2010 Johns Hopkins University

#include <cisstStereoVision/svlFilterInput.h>
#include <cisstStereoVision/svlFilterBase.h>
#include <cisstStereoVision/svlStreamManager.h>
#include <cisstStereoVision/svlStreamBranchSource.h>


svlFilterInput::svlFilterInput(svlFilterBase* filter, bool trunk, const std::string &name) :
    BaseType(name, filter),
    Filter(filter),
    Trunk(trunk),
    Connected(false),
    Connection(0),
    ConnectedFilter(0),
    Type(svlTypeInvalid),
    Buffer(0),
    Timestamp(-1.0)
{
}

svlFilterInput::~svlFilterInput()
{
    if (Connection) Connection->Disconnect();
    if (Buffer) delete Buffer;
}

bool svlFilterInput::ConnectTo(mtsInterfaceOutput * interfaceOutput)
{
    svlFilterOutput * output = dynamic_cast<svlFilterOutput *>(interfaceOutput);
    if (output) {
        output->ConnectInternal(this);
        CMN_LOG_CLASS_INIT_VERBOSE << "ConnectTo: output filter \"" << output->GetName()
                                   << "\" connected to input filter \"" << this->GetName()
                                   << "\"" << std::endl;
        return true;
    }
    CMN_LOG_CLASS_INIT_ERROR << "ConnectTo: provided/output interface \"" << interfaceOutput->GetName()
                             << "\" can't be connected to input filter \"" << this->GetName()
                             << "\" as it is not of type svlFilterOutput" << std::endl;
    return false;
}

bool svlFilterInput::IsTrunk(void) const
{
    return Trunk;
}

svlStreamType svlFilterInput::GetType(void) const
{
    return Type;
}

svlFilterBase* svlFilterInput::GetFilter(void)
{
    return Filter;
}

svlFilterBase* svlFilterInput::GetConnectedFilter(void)
{
    return ConnectedFilter;
}

int svlFilterInput::AddType(svlStreamType type)
{
    // TO DO: figure out if filter needs to be initialized
    unsigned int size = static_cast<unsigned int>(SupportedTypes.size());
    SupportedTypes.resize(size + 1);
    SupportedTypes[size] = type;
    return SVL_OK;
}

bool svlFilterInput::IsConnected(void) const
{
    return Connected;
}

bool svlFilterInput::IsTypeSupported(svlStreamType type)
{
    const unsigned int size = static_cast<unsigned int>(SupportedTypes.size());
    for (unsigned int i = 0; i < size; i ++) {
        if (SupportedTypes[i] == type) return true;
    }
    return false;
}

svlFilterOutput* svlFilterInput::GetConnection(void)
{
    return Connection;
}

int svlFilterInput::DisconnectInternal(void)
{
    // TO DO
    return SVL_FAIL;
}

int svlFilterInput::PushSample(const svlSample* sample)
{
    if (!sample || Trunk || Connected) return SVL_FAIL;

    svlStreamType type = sample->GetType();

    if (Type != svlTypeInvalid) {
        if (Type != type) return SVL_FAIL;
    }
    else {
        if (!Filter || Filter->AutoType) {
            // Automatic setup
            if (!IsTypeSupported(type)) return SVL_FAIL;
            Type = type;
        }
        else {
            // Manual setup
            Type = type;
            if (Filter->OnConnectInput(*this, Type) != SVL_OK) {
                Type = svlTypeInvalid;
                return SVL_FAIL;
            }
        }
    }

    if (!Buffer) Buffer = new svlBufferSample(Type);

    // Store timestamp
    Timestamp = sample->GetTimestamp();

    return Buffer->Push(sample);
}

svlSample* svlFilterInput::PullSample(bool waitfornew, double timeout)
{
    if (!Buffer) return 0;
    return Buffer->Pull(waitfornew, timeout);
}

double svlFilterInput::GetTimestamp(void)
{
    return Timestamp;
}

