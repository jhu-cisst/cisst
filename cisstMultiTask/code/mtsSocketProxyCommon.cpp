// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2013-09-08
//
// Copyright (c) 2013-2014 Johns Hopkins University

#include <cisstMultiTask/mtsSocketProxyCommon.h>

CommandHandle::CommandHandle(char cmd, void *ptr) : cmdType(cmd)
{
    addr = (long long int)ptr;
}

CommandHandle::CommandHandle(const char *str)
{
    FromString(str);
}

CommandHandle::CommandHandle(const std::string &str)
{
    FromString(str);
}

bool CommandHandle::IsValidType(char cmd_type)
{
    return ((cmd_type == 'V') || (cmd_type == 'R') || (cmd_type == 'W') || (cmd_type == 'Q') ||
            (cmd_type == 'v') || (cmd_type == 'r') || (cmd_type == 'w') || (cmd_type == 'q') ||
            (cmd_type == 'I'));
}

bool CommandHandle::IsValid(void) const
{
    return IsValidType(cmdType);
}

int CommandHandle::ToString(char *str) const
{
    str[0] = ' ';  // leading space
    str[1] = cmdType;
    *reinterpret_cast<long long int *>(str+2) = addr;
    return COMMAND_HANDLE_STRING_SIZE;
}

int CommandHandle::ToString(std::string &str) const
{
    str.clear();
    str.reserve(COMMAND_HANDLE_STRING_SIZE);
    str.push_back(' ');
    str.push_back(cmdType);
    str.append(reinterpret_cast<const char *>(&addr), sizeof(long long int));
    return COMMAND_HANDLE_STRING_SIZE;
}

int CommandHandle::FromString(const char *str)
{
    if (str[0] != ' ')
        return 0;
    if (!IsValidType(str[1]))
        return 0;
    cmdType = str[1];
    addr = *reinterpret_cast<const long long int *>(str+2);    
    return COMMAND_HANDLE_STRING_SIZE;
}

int CommandHandle::FromString(const std::string &str)
{
    if (str.size() < sizeof(long long int)+2)
        return 0;
    return FromString(str.data());
}

bool CommandHandle::operator == (const CommandHandle &other) const
{
    return (cmdType == other.cmdType) && (addr == other.addr);
}

bool CommandHandle::operator != (const CommandHandle &other) const
{
    return !(*this == other);
}

CMN_IMPLEMENT_SERVICES(mtsSocketProxyInitData)

mtsSocketProxyInitData::mtsSocketProxyInitData() : mtsGenericObject(), 
    version(mtsSocketProxy::SOCKET_PROXY_VERSION), packetSize(mtsSocketProxy::SOCKET_PROXY_PACKET_SIZE)
{
    getInterfaceDescription[0] = 0;
    getHandleVoid[0] = 0;
    getHandleRead[0] = 0;
    getHandleWrite[0] = 0;
    getHandleQualifiedRead[0] = 0;
    getHandleVoidReturn[0] = 0;
    getHandleWriteReturn[0] = 0;
    eventEnable[0] = 0;
    eventDisable[0] = 0;
}

mtsSocketProxyInitData::mtsSocketProxyInitData(unsigned int psize, mtsFunctionRead *gid, mtsFunctionQualifiedRead *ghv,
                        mtsFunctionQualifiedRead *ghr, mtsFunctionQualifiedRead *ghw, mtsFunctionQualifiedRead *ghqr,
                        mtsFunctionQualifiedRead *ghvr, mtsFunctionQualifiedRead *ghwr,
                        mtsFunctionWrite *ee, mtsFunctionWrite *ed)
                        : mtsGenericObject(), version(mtsSocketProxy::SOCKET_PROXY_VERSION), packetSize(psize)
{
    CommandHandle handle('R', gid);
    handle.ToString(getInterfaceDescription);
    handle = CommandHandle('Q', ghv);
    handle.ToString(getHandleVoid);
    handle = CommandHandle('Q', ghr);
    handle.ToString(getHandleRead);
    handle = CommandHandle('Q', ghw);
    handle.ToString(getHandleWrite);
    handle = CommandHandle('Q', ghqr);
    handle.ToString(getHandleQualifiedRead);
    handle = CommandHandle('Q', ghvr);
    handle.ToString(getHandleVoidReturn);
    handle = CommandHandle('Q', ghwr);
    handle.ToString(getHandleWriteReturn);
    handle = CommandHandle('W', ee);
    handle.ToString(eventEnable);
    handle = CommandHandle('W', ed);
    handle.ToString(eventDisable);
}

void mtsSocketProxyInitData::SerializeBinary(std::ostream & outputStream) const
{
    mtsGenericObject::SerializeBinary(outputStream);
    cmnData<decltype(version)>::SerializeBinary(version, outputStream);
    cmnData<decltype(packetSize)>::SerializeBinary(packetSize, outputStream);
    outputStream.write(getInterfaceDescription, sizeof(getInterfaceDescription));
    outputStream.write(getHandleVoid, sizeof(getHandleVoid));
    outputStream.write(getHandleRead, sizeof(getHandleRead));
    outputStream.write(getHandleWrite, sizeof(getHandleWrite));
    outputStream.write(getHandleQualifiedRead, sizeof(getHandleQualifiedRead));
    outputStream.write(getHandleVoidReturn, sizeof(getHandleVoidReturn));
    outputStream.write(getHandleWriteReturn, sizeof(getHandleWriteReturn));
    outputStream.write(eventEnable, sizeof(eventEnable));
    outputStream.write(eventDisable, sizeof(eventDisable));
}

void mtsSocketProxyInitData::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    mtsGenericObject::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<decltype(version)>::DeSerializeBinary(version, inputStream, localFormat, remoteFormat);
    cmnData<decltype(packetSize)>::DeSerializeBinary(packetSize, inputStream, localFormat, remoteFormat);
    inputStream.read(getInterfaceDescription, sizeof(getInterfaceDescription));
    inputStream.read(getHandleVoid, sizeof(getHandleVoid));
    inputStream.read(getHandleRead, sizeof(getHandleRead));
    inputStream.read(getHandleWrite, sizeof(getHandleWrite));
    inputStream.read(getHandleQualifiedRead, sizeof(getHandleQualifiedRead));
    inputStream.read(getHandleVoidReturn, sizeof(getHandleVoidReturn));
    inputStream.read(getHandleWriteReturn, sizeof(getHandleWriteReturn));
    inputStream.read(eventEnable, sizeof(eventEnable));
    inputStream.read(eventDisable, sizeof(eventDisable));
}

std::string mtsSocketProxyInitData::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "Version: " << version << ", PacketSize: " << packetSize << std::endl;
    return outputStream.str();
}

// Following implementation is incomplete (only handles Version and PacketSize)
void mtsSocketProxyInitData::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, version, packetSize);
}

std::string mtsSocketProxyInitData::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + name + "version"
        + delimiter + name + "packetSize";
}

void mtsSocketProxyInitData::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, version, packetSize);
}

// Following implementation is incomplete (only handles Version and PacketSize)
