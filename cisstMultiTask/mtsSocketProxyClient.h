// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2013-08-06
//
// Copyright (c) 2013-2026 Johns Hopkins University

/*!
  \file
  \brief Declaration of mtsSocketProxyClient
  \ingroup cisstMultiTask
*/

#ifndef _mtsSocketProxyClient_h
#define _mtsSocketProxyClient_h

#include <cisstOSAbstraction/osaSocket.h>
#include <cisstMultiTask/mtsTaskContinuous.h>

#include <cisstMultiTask/mtsSocketProxyCommon.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

class CommandWrapperBase;

#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsSocketProxyClientConstructorArg : public mtsGenericObject
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
public:
    std::string Name;
    std::string IP;
    short Port;

    mtsSocketProxyClientConstructorArg() : mtsGenericObject() {}
    mtsSocketProxyClientConstructorArg(const std::string &name, const std::string &ip, short port) :
        mtsGenericObject(), Name(name), IP(ip), Port(port) {}
    mtsSocketProxyClientConstructorArg(const mtsSocketProxyClientConstructorArg &other) : mtsGenericObject(),
        Name(other.Name), IP(other.IP), Port(other.Port) {}
    ~mtsSocketProxyClientConstructorArg() {}

    void SerializeRaw(std::ostream & outputStream) const override;
    void DeSerializeRaw(std::istream & inputStream) override;

    void ToStream(std::ostream & outputStream) const override;

    /*! Raw text output to stream */
    void ToStreamRaw(std::ostream & outputStream, const char delimiter = ' ',
                     bool headerOnly = false, const std::string & headerPrefix = "") const override;

    /*! Read from an unformatted text input (e.g., one created by ToStreamRaw).
      Returns true if successful. */
    bool FromStreamRaw(std::istream & inputStream, const char delimiter = ' ') override;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsSocketProxyClientConstructorArg);

class CISST_EXPORT mtsSocketProxyClient : public mtsTaskContinuous
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

 protected:

    osaSocket Socket;
    mtsProxySerializer *Serializer;

    mtsSocketProxyInitData ServerData;

    // For memory cleanup
    std::vector<mtsCommandBase *> EventGenerators;

    bool LocalWaiting;
    mtsCommandWriteBase *localUnblockingCommand;
    void LocalUnblockingHandler(const mtsGenericObject &arg);
    // Returns false if timed out
    bool WaitForResponse(double timeoutInSec);

    /*! \brief Create client proxy
      \param providedInterfaceDescription Complete information about provided
      interface to be created with arguments serialized
      \return True if success, false otherwise */
    bool CreateClientProxy(const std::string & providedInterfaceName);

    // For use by MulticastCommandVoidProxy and MulticastCommandWriteProxy
    mtsCommandWriteBase *EventEnableCommand;
    mtsCommandWriteBase *EventDisableCommand;
    void EventEnable(const std::string &eventName, const char *handle);
    void EventDisable(const std::string &eventName, const char *handle);

    void CheckForEvents(double timeoutInSec);

    friend class CommandWrapperBase;
    friend class MulticastCommandVoidProxy;
    friend class MulticastCommandWriteProxy;

 public:
    /*! Constructor
        \param name Name of the client proxy component
        \param ip IP address for corresponding server proxy
        \param port Port for corresponding server proxy (UDP socket)
    */
    mtsSocketProxyClient(const std::string &name, const std::string &ip, short port);

    mtsSocketProxyClient(const mtsSocketProxyClientConstructorArg &arg);


    /*! Destructor */
    virtual ~mtsSocketProxyClient();

    void Configure(const std::string &) override {}

    void Startup(void) override;

    void Run(void) override;

    void Cleanup(void) override;

    // Following used by command wrappers
    bool CheckForEventsImmediate(double timeoutInSec);
    bool Serialize(const mtsGenericObject & originalObject, std::string & serializedObject);
    bool DeSerialize(const std::string & serializedObject, mtsGenericObject & originalObject);
    mtsGenericObject * DeSerialize(const std::string & serializedObject);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsSocketProxyClient)

#endif // _mtsSocketProxyClient_h
