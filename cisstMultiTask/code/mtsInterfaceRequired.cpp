// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet
// Created on: 2008-11-13
//
// Copyright (c) 2008-2025 Johns Hopkins University

#include <cisstMultiTask/mtsInterfaceRequired.h>

#include <cisstMultiTask/mtsFunctionVoid.h>
#include <cisstMultiTask/mtsFunctionVoidReturn.h>
#include <cisstMultiTask/mtsFunctionWrite.h>
#include <cisstMultiTask/mtsFunctionWriteReturn.h>
#include <cisstMultiTask/mtsFunctionRead.h>
#include <cisstMultiTask/mtsFunctionQualifiedRead.h>
#include <cisstMultiTask/mtsEventReceiver.h>

#include <cisstCommon/cmnStrings.h>
#include <cisstMultiTask/mtsSerializer.h>
#include <cisstCommon/cmnDataFunctions.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsParameterTypes.h>

mtsInterfaceRequired::mtsInterfaceRequired(const std::string & interfaceName,
                                           mtsComponent * component,
                                           mtsMailBox * mailBox,
                                           mtsRequiredType required):
    mtsInterface(interfaceName, component),
    Required(required),
    MailBox(mailBox),
    InterfaceProvided(0),
    MailBoxSize(DEFAULT_MAIL_BOX_AND_ARGUMENT_QUEUES_SIZE),
    ArgumentQueuesSize(DEFAULT_MAIL_BOX_AND_ARGUMENT_QUEUES_SIZE),
    FunctionsVoid("FunctionsVoid"),
    FunctionsVoidReturn("FunctionsVoidReturn"),
    FunctionsWrite("FunctionsWrite"),
    FunctionsWriteReturn("FunctionsWriteReturn"),
    FunctionsRead("FunctionsRead"),
    FunctionsQualifiedRead("FunctionsQualifiedRead"),
    EventReceiversVoid("EventReceiversVoid"),
    EventReceiversWrite("EventReceiversWrite"),
    EventHandlersVoid("EventHandlersVoid"),
    EventHandlersWrite("EventHandlersWrite")
{
    FunctionsVoid.SetOwner(*this);
    FunctionsVoidReturn.SetOwner(*this);
    FunctionsWrite.SetOwner(*this);
    FunctionsWriteReturn.SetOwner(*this);
    FunctionsRead.SetOwner(*this);
    FunctionsQualifiedRead.SetOwner(*this);
    EventReceiversVoid.SetOwner(*this);
    EventReceiversWrite.SetOwner(*this);
    EventHandlersVoid.SetOwner(*this);
    EventHandlersWrite.SetOwner(*this);
}


mtsInterfaceRequired::~mtsInterfaceRequired()
{
    FunctionsVoid.DeleteAll();
    FunctionsVoidReturn.DeleteAll();
    FunctionsWrite.DeleteAll();
    FunctionsWriteReturn.DeleteAll();
    FunctionsRead.DeleteAll();
    FunctionsQualifiedRead.DeleteAll();
}


osaThreadSignal* mtsInterfaceRequired::GetThreadSignal(void)
{
    return &ThreadSignalForBlockingCommands;
}


const mtsInterfaceProvided * mtsInterfaceRequired::GetConnectedInterface(void) const
{
    return InterfaceProvided;
}


bool mtsInterfaceRequired::SetMailBoxSize(size_t desiredSize)
{
    if (!this->MailBox) {
        this->Logger()->warn("{}{}{}", "SetMailBoxSize: interface \"", this->GetFullName(), "\" is not queuing commands, calling SetMailBoxSize has no effect");
        return false;
    }
    if (this->GetConnectedInterface()) {
        this->Logger()->error("{}{}{}", "SetMailBoxSize: interface \"", this->GetFullName(), "\", can't modify mail box size while the interface is connected.");
        return false;
    }
    this->MailBoxSize = desiredSize;
    this->MailBox->SetSize(desiredSize);
    return true;
}


bool mtsInterfaceRequired::SetArgumentQueuesSize(size_t desiredSize)
{
    if (!this->MailBox) {
        this->Logger()->warn("{}{}{}", "SetArgumentQueuesSize: interface \"", this->GetFullName(), "\" is not queuing commands, calling SetArgumentQueuesSize has no effect");
        return false;
    }
    if (this->GetConnectedInterface()) {
        this->Logger()->error("{}{}{}", "SetArgumentQueuesSize: interface \"", this->GetFullName(), "\", can't modify argument queues size while the interface is connected.");
        return false;
    }
    if (desiredSize > this->MailBoxSize) {
        this->Logger()->warn("{}{}{}{}) is smaller than command mail box size ({}), the extra space won't be used", "SetArgumentQueuesSize: interface \"", this->GetFullName(), "\" new size (", desiredSize, this->MailBoxSize);
    }
    this->ArgumentQueuesSize = desiredSize;
    return true;
}


bool mtsInterfaceRequired::SetMailBoxAndArgumentQueuesSize(size_t desiredSize)
{
    return (this->SetMailBoxSize(desiredSize)
            && this->SetArgumentQueuesSize(desiredSize));
}


bool mtsInterfaceRequired::UseQueueBasedOnInterfacePolicy(mtsEventQueueingPolicy queueingPolicy,
                                                          const std::string & methodName,
                                                          const std::string & eventName)
{
    bool interfaceHasMailbox = (this->MailBox != 0);
    if (interfaceHasMailbox) {
        if (queueingPolicy == MTS_EVENT_NOT_QUEUED) {
            this->Logger()->debug("{}{}{}{}{}{}", methodName, ": event handler for \"", eventName, "\" will not be queued while the corresponding required interface \"", this->GetFullName(), "\" uses queued event handlers by default.");
            return false;
        } else {
            return true;
        }
    } else {
        if (queueingPolicy == MTS_EVENT_QUEUED) {
            this->Logger()->error("{}{}{}{}{}{}", methodName, ": event handler for \"", eventName, "\" has been added as queued while the corresponding required interface \"", this->GetFullName(), "\" has been created without a mailbox.");
            return true;
        } else {
            return false;
        }
    }
}


bool mtsInterfaceRequired::AddEventHandlerToReceiver(const std::string & eventName, mtsCommandVoid * handler) const
{
    bool result = false;
    ReceiverVoidInfo * receiverInfo = EventReceiversVoid.GetItem(eventName, spdlog::level::debug);
    if (receiverInfo) {
        receiverInfo->Pointer->SetHandlerCommand(handler);
        result = true;
    }
    return result;
}


bool mtsInterfaceRequired::AddEventHandlerToReceiver(const std::string & eventName, mtsCommandWriteBase * handler) const
{
    bool result = false;
    ReceiverWriteInfo *receiverInfo = EventReceiversWrite.GetItem(eventName, spdlog::level::debug);
    if (receiverInfo) {
        receiverInfo->Pointer->SetHandlerCommand(handler);
        result = true;
    }
    return result;
}


mtsInterfaceRequiredDescription mtsInterfaceRequired::GetDescription() const
{
    mtsInterfaceRequiredDescription desc;
    desc.InterfaceName = GetName();
    GetDescription(desc);
    return desc;
}

std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctions(void) const
{
    std::vector<std::string> commands = GetNamesOfFunctionsVoid();
    std::vector<std::string> tmp = GetNamesOfFunctionsVoidReturn();
    commands.insert(commands.begin(), tmp.begin(), tmp.end());
    tmp.clear();
    tmp = GetNamesOfFunctionsWrite();
    commands.insert(commands.begin(), tmp.begin(), tmp.end());
    tmp.clear();
    tmp = GetNamesOfFunctionsWriteReturn();
    commands.insert(commands.begin(), tmp.begin(), tmp.end());
    tmp.clear();
    tmp = GetNamesOfFunctionsRead();
    commands.insert(commands.begin(), tmp.begin(), tmp.end());
    tmp.clear();
    tmp = GetNamesOfFunctionsQualifiedRead();
    commands.insert(commands.begin(), tmp.begin(), tmp.end());
    return commands;
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctionsVoid(void) const
{
    return FunctionsVoid.GetNames();
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctionsVoidReturn(void) const
{
    return FunctionsVoidReturn.GetNames();
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctionsWrite(void) const
{
    return FunctionsWrite.GetNames();
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctionsWriteReturn(void) const
{
    return FunctionsWriteReturn.GetNames();
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctionsRead(void) const
{
    return FunctionsRead.GetNames();
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfFunctionsQualifiedRead(void) const
{
    return FunctionsQualifiedRead.GetNames();
}

mtsFunctionVoid * mtsInterfaceRequired::GetFunctionVoid(const std::string & functionName) const
{
    return dynamic_cast<mtsFunctionVoid *>(FunctionsVoid.GetItem(functionName, spdlog::level::err)->Pointer);
}

mtsFunctionVoidReturn * mtsInterfaceRequired::GetFunctionVoidReturn(const std::string & functionName) const
{
    return dynamic_cast<mtsFunctionVoidReturn *>(FunctionsVoidReturn.GetItem(functionName, spdlog::level::err)->Pointer);
}

mtsFunctionWrite * mtsInterfaceRequired::GetFunctionWrite(const std::string & functionName) const
{
    return dynamic_cast<mtsFunctionWrite *>(FunctionsWrite.GetItem(functionName, spdlog::level::err)->Pointer);
}

mtsFunctionWriteReturn * mtsInterfaceRequired::GetFunctionWriteReturn(const std::string & functionName) const
{
    return dynamic_cast<mtsFunctionWriteReturn *>(FunctionsWriteReturn.GetItem(functionName, spdlog::level::err)->Pointer);
}

mtsFunctionRead * mtsInterfaceRequired::GetFunctionRead(const std::string & functionName) const
{
    return dynamic_cast<mtsFunctionRead *>(FunctionsRead.GetItem(functionName, spdlog::level::err)->Pointer);
}

mtsFunctionQualifiedRead * mtsInterfaceRequired::GetFunctionQualifiedRead(const std::string & functionName) const
{
    return dynamic_cast<mtsFunctionQualifiedRead *>(FunctionsQualifiedRead.GetItem(functionName, spdlog::level::err)->Pointer);
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfEventHandlersVoid(void) const
{
    return EventHandlersVoid.GetNames();
}


std::vector<std::string> mtsInterfaceRequired::GetNamesOfEventHandlersWrite(void) const
{
    return EventHandlersWrite.GetNames();
}


mtsCommandVoid * mtsInterfaceRequired::GetEventHandlerVoid(const std::string & eventName) const
{
    return EventHandlersVoid.GetItem(eventName);
}


mtsCommandWriteBase * mtsInterfaceRequired::GetEventHandlerWrite(const std::string & eventName) const
{
    return EventHandlersWrite.GetItem(eventName);
}


bool mtsInterfaceRequired::ConnectTo(mtsInterfaceProvided * interfaceProvided)
{
    // get the end user interface
    mtsInterfaceProvided * endUserInterface = interfaceProvided->GetEndUserInterface(this->GetName());
    if (!endUserInterface) {
        this->Logger()->error("{}{}{}{}{}", "ConnectTo: failed to get an end user provided interface for \"", interfaceProvided->GetFullName(), "\" while connecting the required interface \"", this->GetFullName(), "\"");
        return false;
    }
    // provide a different log message based on result
    if (endUserInterface == interfaceProvided) {
        this->Logger()->info("{}{}{}{}{}", "ConnectTo: connecting required interface \"", this->GetFullName(), "\" to existing provided interface \"", endUserInterface->GetFullName(), "\"");
    } else {
        this->Logger()->info("{}{}{}{}{}", "ConnectTo: connecting required interface \"", this->GetFullName(), "\" to newly created provided interface \"", endUserInterface->GetFullName(), "\"");
    }

    bool success = BindCommands(endUserInterface);
    mtsEventHandlerList eventList(endUserInterface);
    GetEventList(eventList);
    endUserInterface->AddObserverList(eventList, eventList);
    if (!CheckEventList(eventList))
        success = false;

    return success;
}


bool mtsInterfaceRequired::DetachCommands(void)
{
    // Set pointer to interface provided to 0.
    // We do this first so that if the component is still running (e.g., this required interface
    // is MTS_OPTIONAL), it will detect that the required interface is disconnected before trying
    // to invoke any function objects that may be in the process of being detached.
    InterfaceProvided = 0;

    // In the future, it may be better to set the pointers to NOPVoid, NOPRead, etc., which can
    // be static members of the corresponding command classes.
    FunctionInfoMapType::iterator iter;
    for (iter = FunctionsVoid.begin(); iter != FunctionsVoid.end(); iter++) {
        iter->second->Detach();
    }
    for (iter = FunctionsVoidReturn.begin(); iter != FunctionsVoidReturn.end(); iter++) {
        iter->second->Detach();
    }
    for (iter = FunctionsWrite.begin(); iter != FunctionsWrite.end(); iter++) {
        iter->second->Detach();
    }
    for (iter = FunctionsWriteReturn.begin(); iter != FunctionsWriteReturn.end(); iter++) {
        iter->second->Detach();
    }
    for (iter = FunctionsRead.begin(); iter != FunctionsRead.end(); iter++) {
        iter->second->Detach();
    }
    for (iter = FunctionsQualifiedRead.begin(); iter != FunctionsQualifiedRead.end(); iter++) {
        iter->second->Detach();
    }
    return true;
}


mtsRequiredType mtsInterfaceRequired::IsRequired(void) const
{
    return this->Required;
}


bool mtsInterfaceRequired::AddSystemEventHandlers(void)
{
    mtsCommandVoid * voidCommand =
        this->AddEventHandlerVoid(&mtsInterfaceRequired::BlockingCommandExecutedHandler,
                                  this, "BlockingCommandExecuted",
                                  MTS_EVENT_NOT_QUEUED);
    if (!(voidCommand)) {
        this->Logger()->error("{}{}{}", "AddSystemEventHandlers: unable to add void event handler \"BlockingCommandExecuted\" to interface \"", this->GetFullName(), "\"");
        return false;
    }
    voidCommand =
        this->AddEventHandlerVoid(&mtsInterfaceRequired::BlockingCommandReturnExecutedHandler,
                                  this, "BlockingCommandReturnExecuted",
                                  MTS_EVENT_NOT_QUEUED);
    if (!(voidCommand)) {
        this->Logger()->error("{}{}{}", "AddSystemEventHandlers: unable to add void event handler \"BlockingCommandReturnExecuted\" to interface \"", this->GetFullName(), "\"");
        return false;
    }
    return true;
}


void mtsInterfaceRequired::BlockingCommandExecutedHandler(void)
{
    this->ThreadSignalForBlockingCommands.Raise();
}


void mtsInterfaceRequired::BlockingCommandReturnExecutedHandler(void)
{
    this->ThreadSignalForBlockingCommands.Raise();
}


bool mtsInterfaceRequired::BindCommands(mtsInterfaceProvided * interfaceProvided)
{
    bool success = true;
    bool result;
    if (!interfaceProvided) {
        this->Logger()->error("{}{}{}", "BindCommands: required interface \"", this->GetFullName(), "\" is not connected to a valid provided interface");
        return false;
    }

    // Bind the command pointers. This may not be thread-safe if the
    // client component is active. We could execute this in the thread
    // of the client component to achieve thread-safety (see, for
    // example, the way that GetEndUserInterface and AddObserverList
    // are executed in the thread of the server component). For now,
    // we assume that the client component (with required interface)
    // will not be active during the connection process, though the
    // server component (with provided interface) might be
    // active. Note also that we set the InterfaceProvided member data
    // at the end of this function, so that the required interface is
    // not considered connected until after the command binding is
    // done (though event receivers/handlers have yet to be set up).

    FunctionInfoMapType::iterator iter;
    mtsFunctionVoid * functionVoid;
    for (iter = FunctionsVoid.begin();
         iter != FunctionsVoid.end();
         iter++) {
        if (!iter->second->Pointer) {
            this->Logger()->error("{}{}{}{}{}", "BindCommands: found null function pointer for void command \"", iter->first, "\" in interface \"", this->GetFullName(), "\"");
            result = false;
        } else {
            functionVoid = dynamic_cast<mtsFunctionVoid *>(iter->second->Pointer);
            if (!functionVoid) {
                this->Logger()->error("{}{}{}{}{}{}{}", "BindCommands: incorrect function pointer for void command \"", iter->first, "\" in interface \"", this->GetFullName(), "\" (got \"", typeid(iter->second->Pointer).name(), "\")");
                result = false;
            } else {
                result = functionVoid->Bind(interfaceProvided->GetCommandVoid(iter->first, iter->second->Required));
                if (!result) {
                    if (iter->second->Required == MTS_OPTIONAL) {
                        this->Logger()->info("{}{}{}{}{}{}{}{}", "BindCommands: couldn't find optional void command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsVoid()));
                    } else {
                        this->Logger()->warn("{}{}{}{}{}{}{}{}", "BindCommands: failed for void command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsVoid()));
                    }
                } else {
                    this->Logger()->debug("{}{}{}{}{}{}{}", "BindCommands: succeeded for void command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
                }
            }
        }
        if (iter->second->Required == MTS_OPTIONAL) {
            result = true;
        }
        success &= result;
    }

    mtsFunctionVoidReturn * functionVoidReturn;
    for (iter = FunctionsVoidReturn.begin();
         iter != FunctionsVoidReturn.end();
         iter++) {
        if (!iter->second->Pointer) {
            this->Logger()->error("{}{}{}{}{}", "BindCommands: found null function pointer for void with return command \"", iter->first, "\" in interface \"", this->GetFullName(), "\"");
            result = false;
        } else {
            functionVoidReturn = dynamic_cast<mtsFunctionVoidReturn *>(iter->second->Pointer);
            if (!functionVoidReturn) {
                this->Logger()->error("{}{}{}{}{}{}{}", "BindCommands: incorrect function pointer for void with return command \"", iter->first, "\" in interface \"", this->GetFullName(), "\" (got \"", typeid(iter->second->Pointer).name(), "\")");
                result = false;
            } else {
                result = functionVoidReturn->Bind(interfaceProvided->GetCommandVoidReturn(iter->first, iter->second->Required));
                if (!result) {
                    if (iter->second->Required == MTS_OPTIONAL) {
                        this->Logger()->info("{}{}{}{}{}{}{}{}", "BindCommands: couldn't find optional void with return command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsVoidReturn()));
                    } else {
                        this->Logger()->warn("{}{}{}{}{}{}{}{}", "BindCommands: failed for void with return command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsVoidReturn()));
                    }
                } else {
                    this->Logger()->debug("{}{}{}{}{}{}{}", "BindCommands: succeeded for void with return command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
                }
            }
        }
        if (iter->second->Required == MTS_OPTIONAL) {
            result = true;
        }
        success &= result;
    }

    mtsFunctionWrite * functionWrite;
    for (iter = FunctionsWrite.begin();
         iter != FunctionsWrite.end();
         iter++) {
        if (!iter->second->Pointer) {
            this->Logger()->error("{}{}{}{}{}", "BindCommands: found null function pointer for write command \"", iter->first, "\" in interface \"", this->GetFullName(), "\"");
            result = false;
        } else {
            functionWrite = dynamic_cast<mtsFunctionWrite *>(iter->second->Pointer);
            if (!functionWrite) {
                this->Logger()->error("{}{}{}{}{}{}{}", "BindCommands: incorrect function pointer for write command \"", iter->first, "\" in interface \"", this->GetFullName(), "\" (got \"", typeid(iter->second->Pointer).name(), "\")");
                result = false;
            } else {
                result = functionWrite->Bind(interfaceProvided->GetCommandWrite(iter->first, iter->second->Required));
                if (!result) {
                    if (iter->second->Required == MTS_OPTIONAL) {
                        this->Logger()->info("{}{}{}{}{}{}{}{}", "BindCommands: couldn't find optional write command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsWrite()));
                    } else {
                        this->Logger()->warn("{}{}{}{}{}{}{}{}", "BindCommands: failed for write command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsWrite()));
                    }
                } else {
                    this->Logger()->debug("{}{}{}{}{}{}{}", "BindCommands: succeeded for write command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
                }
            }
        }
        if (iter->second->Required == MTS_OPTIONAL) {
            result = true;
        }
        success &= result;
    }

    mtsFunctionWriteReturn * functionWriteReturn;
    for (iter = FunctionsWriteReturn.begin();
         iter != FunctionsWriteReturn.end();
         iter++) {
        if (!iter->second->Pointer) {
            this->Logger()->error("{}{}{}{}{}", "BindCommands: found null function pointer for write with return command \"", iter->first, "\" in interface \"", this->GetFullName(), "\"");
            result = false;
        } else {
            functionWriteReturn = dynamic_cast<mtsFunctionWriteReturn *>(iter->second->Pointer);
            if (!functionWriteReturn) {
                this->Logger()->error("{}{}{}{}{}{}{}", "BindCommands: incorrect function pointer for write with return command \"", iter->first, "\" in interface \"", this->GetFullName(), "\" (got \"", typeid(iter->second->Pointer).name(), "\")");
                result = false;
            } else {
                result = functionWriteReturn->Bind(interfaceProvided->GetCommandWriteReturn(iter->first, iter->second->Required));
                if (!result) {
                    if (iter->second->Required == MTS_OPTIONAL) {
                        this->Logger()->info("{}{}{}{}{}{}{}{}", "BindCommands: couldn't find optional write with return command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsWriteReturn()));
                    } else {
                        this->Logger()->warn("{}{}{}{}{}{}{}{}", "BindCommands: failed for write with return command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsWriteReturn()));
                    }
                } else {
                    this->Logger()->debug("{}{}{}{}{}{}{}", "BindCommands: succeeded for write with return command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
                }
            }
        }
        if (iter->second->Required == MTS_OPTIONAL) {
            result = true;
        }
        success &= result;
    }

    mtsFunctionRead * functionRead;
    for (iter = FunctionsRead.begin();
         iter != FunctionsRead.end();
         iter++) {
        if (!iter->second->Pointer) {
            this->Logger()->error("{}{}{}{}{}", "BindCommands: found null function pointer for read command \"", iter->first, "\" in interface \"", this->GetFullName(), "\"");
            result = false;
        } else {
            functionRead = dynamic_cast<mtsFunctionRead *>(iter->second->Pointer);
            if (!functionRead) {
                this->Logger()->error("{}{}{}{}{}{}{}", "BindCommands: incorrect function pointer for read command \"", iter->first, "\" in interface \"", this->GetFullName(), "\" (got \"", typeid(iter->second->Pointer).name(), "\")");
                result = false;
            } else {
                result = functionRead->Bind(interfaceProvided->GetCommandRead(iter->first, iter->second->Required));
                if (!result) {
                    if (iter->second->Required == MTS_OPTIONAL) {
                        this->Logger()->info("{}{}{}{}{}{}{}{}", "BindCommands: couldn't find optional read command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsRead()));
                    } else {
                        this->Logger()->warn("{}{}{}{}{}{}{}{}", "BindCommands: failed for read command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsRead()));
                    }
                } else {
                    this->Logger()->debug("{}{}{}{}{}{}{}", "BindCommands: succeeded for read command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
                }
            }
        }
        if (iter->second->Required == MTS_OPTIONAL) {
            result = true;
        }
        success &= result;
    }

    mtsFunctionQualifiedRead * functionQualifiedRead;
    for (iter = FunctionsQualifiedRead.begin();
         iter != FunctionsQualifiedRead.end();
         iter++) {
        if (!iter->second->Pointer) {
            this->Logger()->error("{}{}{}{}{}", "BindCommands: found null function pointer for qualified read command \"", iter->first, "\" in interface \"", this->GetFullName(), "\"");
            result = false;
        } else {
            functionQualifiedRead = dynamic_cast<mtsFunctionQualifiedRead *>(iter->second->Pointer);
            if (!functionQualifiedRead) {
                this->Logger()->error("{}{}{}{}{}{}{}", "BindCommands: incorrect function pointer for qualified read command \"", iter->first, "\" in interface \"", this->GetFullName(), "\" (got \"", typeid(iter->second->Pointer).name(), "\")");
                result = false;
            } else {
                result = functionQualifiedRead->Bind(interfaceProvided->GetCommandQualifiedRead(iter->first, iter->second->Required));
                if (!result) {
                    if (iter->second->Required == MTS_OPTIONAL) {
                        this->Logger()->info("{}{}{}{}{}{}{}{}", "BindCommands: couldn't find optional qualified read command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsQualifiedRead()));
                    } else {
                        this->Logger()->warn("{}{}{}{}{}{}{}{}", "BindCommands: failed for qualified read command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\"), the following commands are available: ", cmnDataHumanReadable(interfaceProvided->GetNamesOfCommandsQualifiedRead()));
                    }
                } else {
                    this->Logger()->debug("{}{}{}{}{}{}{}", "BindCommands: succeeded for qualified read command \"", iter->first, "\" (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
                }
            }
        }
        if (iter->second->Required == MTS_OPTIONAL) {
            result = true;
        }
        success &= result;
    }

    if (!success) {
        this->Logger()->error("{}{}{}{}{}", "BindCommands: required commands missing (connecting \"", this->GetFullName(), "\" to \"", interfaceProvided->GetFullName(), "\")");
    }
    // Save pointer to provided interface in class
    InterfaceProvided = interfaceProvided;
    return success;
}


void mtsInterfaceRequired::GetEventList(mtsEventHandlerList & eventList)
{
    // Make sure event list is empty
    eventList.VoidEvents.clear();
    eventList.WriteEvents.clear();

    EventReceiverVoidMapType::iterator iterReceiverVoid;
    for (iterReceiverVoid = EventReceiversVoid.begin();
         iterReceiverVoid != EventReceiversVoid.end();
         iterReceiverVoid++) {
        eventList.VoidEvents.push_back(mtsEventHandlerList::InfoVoid(iterReceiverVoid->first,
                                                                     iterReceiverVoid->second->Pointer->GetCommand(),
                                                                     iterReceiverVoid->second->Required));
    }

    EventReceiverWriteMapType::iterator iterReceiverWrite;
    for (iterReceiverWrite = EventReceiversWrite.begin();
         iterReceiverWrite != EventReceiversWrite.end();
         iterReceiverWrite++) {
        eventList.WriteEvents.push_back(mtsEventHandlerList::InfoWrite(iterReceiverWrite->first,
                                                                       iterReceiverWrite->second->Pointer->GetCommand(),
                                                                       iterReceiverWrite->second->Required));
    }

    EventHandlerVoidMapType::iterator iterEventVoid;
    for (iterEventVoid = EventHandlersVoid.begin();
         iterEventVoid != EventHandlersVoid.end();
         iterEventVoid++) {
        // First, attempt to add it to the event receiver (if one is present).
        // If there is no event receiver, add it directly to the provided interface.
        // Note that event handlers are considered optional.
        if (!AddEventHandlerToReceiver(iterEventVoid->first, iterEventVoid->second))
            eventList.VoidEvents.push_back(mtsEventHandlerList::InfoVoid(iterEventVoid->first,
                                                                         iterEventVoid->second,
                                                                         MTS_OPTIONAL));
    }

    EventHandlerWriteMapType::iterator iterEventWrite;
    for (iterEventWrite = EventHandlersWrite.begin();
         iterEventWrite != EventHandlersWrite.end();
         iterEventWrite++) {
        // First, attempt to add it to the event receiver (if one is present)
        // If there is no event receiver, add it directly to the provided interface
        // Note that event handlers are considered optional.
        if (!AddEventHandlerToReceiver(iterEventWrite->first, iterEventWrite->second))
            eventList.WriteEvents.push_back(mtsEventHandlerList::InfoWrite(iterEventWrite->first,
                                                                           iterEventWrite->second,
                                                                           MTS_OPTIONAL));
    }

    eventList.SetValid(true);
}


// PK: This could be moved out of mtsInterfaceRequired (perhaps to mtspEventHandlerList?)
bool mtsInterfaceRequired::CheckEventList(mtsEventHandlerList & eventList) const
{
    bool success = true;
    // Now, check the results
    size_t i;
    for (i = 0; i < eventList.VoidEvents.size(); i++) {
        if (!eventList.VoidEvents[i].Result) {
            this->Logger()->debug("{}{}{}{}{}{}{}", "CheckEventList: failed to add observer for void event \"", eventList.VoidEvents[i].EventName, "\" (connecting \"", this->GetFullName(), "\" to \"", eventList.Provided->GetFullName(), "\")");
            if (eventList.VoidEvents[i].Required == MTS_REQUIRED) {
                success = false;
            }
        } else {
            this->Logger()->debug("{}{}{}{}{}{}{}", "CheckEventList: succeeded to add observer for void event \"", eventList.VoidEvents[i].EventName, "\" (connecting \"", this->GetFullName(), "\" to \"", eventList.Provided->GetFullName(), "\")");
        }
    }

    for (i = 0; i < eventList.WriteEvents.size(); i++) {
        if (!eventList.WriteEvents[i].Result) {
            this->Logger()->debug("{}{}{}{}{}{}{}", "CheckEventList: failed to add observer for write event \"", eventList.WriteEvents[i].EventName, "\" (connecting \"", this->GetFullName(), "\" to \"", eventList.Provided->GetFullName(), "\")");
            if (eventList.WriteEvents[i].Required == MTS_REQUIRED) {
                success = false;
            }
        } else {
            this->Logger()->debug("{}{}{}{}{}{}{}", "CheckEventList: succeeded to add observer for write event \"", eventList.WriteEvents[i].EventName, "\" (connecting \"", this->GetFullName(), "\" to \"", eventList.Provided->GetFullName(), "\")");
        }
    }
    return success;
}


void mtsInterfaceRequired::DisableAllEvents(void)
{
    EventHandlersVoid.ForEachVoid(&mtsCommandBase::Disable);
    EventHandlersWrite.ForEachVoid(&mtsCommandBase::Disable);
}


void mtsInterfaceRequired::EnableAllEvents(void)
{
    EventHandlersVoid.ForEachVoid(&mtsCommandBase::Enable);
    EventHandlersWrite.ForEachVoid(&mtsCommandBase::Enable);
}


size_t mtsInterfaceRequired::ProcessMailBoxes(void)
{
    // one of constructor of mtsInterfaceRequired allows a null
    // pointer to be passed as the second argument. This is used
    // for the ExecIn interface.
    if (!MailBox) {
        //this->Logger()->warn("{}{}{}", "ProcessMailBoxes: called on interface \""
        //, this->GetFullName(), "\" which doesn't have a mail box.");
        return 0;
    }

    size_t numberOfCommands = 0;
    while (MailBox->ExecuteNext()) {
        numberOfCommands++;
    }
    return numberOfCommands;
}


std::string mtsInterfaceRequired::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "Required Interface name: " << this->GetFullName() << std::endl;
    FunctionsVoid.ToStream(outputStream);
    FunctionsRead.ToStream(outputStream);
    FunctionsWrite.ToStream(outputStream);
    FunctionsQualifiedRead.ToStream(outputStream);
    EventHandlersVoid.ToStream(outputStream);
    EventHandlersWrite.ToStream(outputStream);
    return outputStream.str();
}


bool mtsInterfaceRequired::AddFunction(const std::string & functionName, mtsFunctionVoid & function,
                                       mtsRequiredType required)
{
    function.SetThreadSignal(&(this->ThreadSignalForBlockingCommands));
    return FunctionsVoid.AddItem(functionName, new FunctionInfo(function, required));
}


bool mtsInterfaceRequired::AddFunction(const std::string & functionName, mtsFunctionVoidReturn & function,
                                       mtsRequiredType required)
{
    function.SetThreadSignal(&(this->ThreadSignalForBlockingCommands));
    return FunctionsVoidReturn.AddItem(functionName, new FunctionInfo(function, required));
}


bool mtsInterfaceRequired::AddFunction(const std::string & functionName, mtsFunctionWrite & function,
                                       mtsRequiredType required)
{
    function.SetThreadSignal(&(this->ThreadSignalForBlockingCommands));
    return FunctionsWrite.AddItem(functionName, new FunctionInfo(function, required));
}


bool mtsInterfaceRequired::AddFunction(const std::string & functionName, mtsFunctionWriteReturn & function,
                                       mtsRequiredType required)
{
    function.SetThreadSignal(&(this->ThreadSignalForBlockingCommands));
    return FunctionsWriteReturn.AddItem(functionName, new FunctionInfo(function, required));
}


bool mtsInterfaceRequired::AddFunction(const std::string & functionName, mtsFunctionRead & function,
                                       mtsRequiredType required)
{
    function.SetThreadSignal(&(this->ThreadSignalForBlockingCommands));
    return FunctionsRead.AddItem(functionName, new FunctionInfo(function, required));
}


bool mtsInterfaceRequired::AddFunction(const std::string & functionName, mtsFunctionQualifiedRead & function,
                                       mtsRequiredType required)
{
    function.SetThreadSignal(&(this->ThreadSignalForBlockingCommands));
    return FunctionsQualifiedRead.AddItem(functionName, new FunctionInfo(function, required));
}


bool mtsInterfaceRequired::AddEventReceiver(const std::string & eventName, mtsEventReceiverVoid & receiver, mtsRequiredType required)
{
    receiver.SetRequired(eventName, this);
    return EventReceiversVoid.AddItem(eventName, new ReceiverVoidInfo(receiver, required));
}


bool mtsInterfaceRequired::AddEventReceiver(const std::string & eventName, mtsEventReceiverWrite & receiver, mtsRequiredType required)
{
    receiver.SetRequired(eventName, this);
    return EventReceiversWrite.AddItem(eventName, new ReceiverWriteInfo(receiver, required));
}


mtsCommandVoid * mtsInterfaceRequired::AddEventHandlerVoid(const mtsCallableVoid & callable,
                                                           const std::string & eventName,
                                                           mtsEventQueueingPolicy queueingPolicy)
{
    CMN_ASSERT(callable);
    bool queued = this->UseQueueBasedOnInterfacePolicy(queueingPolicy, "AddEventHandlerVoid", eventName);
    if (queued) {
        if (MailBox) {
            EventHandlersVoid.AddItem(eventName, new mtsCommandQueuedVoid(callable, eventName, MailBox, this->ArgumentQueuesSize));
        } else {
            this->Logger()->error("{}{}{}", "No mailbox for queued event handler void \"", eventName, "\"");
        }
    } else {
        EventHandlersVoid.AddItem(eventName, new mtsCommandVoid(callable, eventName));
    }
    mtsCommandVoid * handler = EventHandlersVoid.GetItem(eventName);
    AddEventHandlerToReceiver(eventName, handler);  // does nothing if event receiver does not exist
    return handler;
}


bool mtsInterfaceRequired::RemoveEventHandlerVoid(const std::string & eventName)
{
    mtsCommandVoid * handler = 0;
    AddEventHandlerToReceiver(eventName, handler);
    return EventHandlersVoid.RemoveItem(eventName, spdlog::level::warn);
}


bool mtsInterfaceRequired::RemoveEventHandlerWrite(const std::string & eventName)
{
    mtsCommandWriteBase * handler = 0;
    AddEventHandlerToReceiver(eventName, handler);
    return EventHandlersWrite.RemoveItem(eventName, spdlog::level::warn);
}

void mtsInterfaceRequired::GetDescription(mtsInterfaceRequiredDescription & requiredInterfaceDescription) const
{
    // Serializer initialization
    std::stringstream streamBuffer;
    mtsSerializer serializer(streamBuffer);

    // Extract "IsRequired" attribute
    requiredInterfaceDescription.IsRequired = (IsRequired() == MTS_REQUIRED);

    // Extract void functions
    requiredInterfaceDescription.FunctionVoidNames = GetNamesOfFunctionsVoid();
    // Extract write functions
    requiredInterfaceDescription.FunctionWriteNames = GetNamesOfFunctionsWrite();
    // Extract read functions
    requiredInterfaceDescription.FunctionReadNames = GetNamesOfFunctionsRead();
    // Extract qualified read functions
    requiredInterfaceDescription.FunctionQualifiedReadNames = GetNamesOfFunctionsQualifiedRead();
    // Extract void return functions
    requiredInterfaceDescription.FunctionVoidReturnNames = GetNamesOfFunctionsVoidReturn();
    // Extract write return functions
    requiredInterfaceDescription.FunctionWriteReturnNames = GetNamesOfFunctionsWriteReturn();

    // Extract void event handlers
    mtsCommandVoidDescription elementEventVoidHandler;
    mtsInterfaceRequired::EventHandlerVoidMapType::MapType::const_iterator itVoid = EventHandlersVoid.begin();
    const mtsInterfaceRequired::EventHandlerVoidMapType::MapType::const_iterator itVoidEnd = EventHandlersVoid.end();
    for (; itVoid != itVoidEnd; ++itVoid) {
        elementEventVoidHandler.Name = itVoid->second->GetName();
        requiredInterfaceDescription.EventHandlersVoid.push_back(elementEventVoidHandler);
    }

    // Extract write event handlers
    mtsCommandWriteDescription elementEventWriteHandler;
    mtsInterfaceRequired::EventHandlerWriteMapType::MapType::const_iterator itWrite = EventHandlersWrite.begin();
    const mtsInterfaceRequired::EventHandlerWriteMapType::MapType::const_iterator itWriteEnd = EventHandlersWrite.end();
    for (; itWrite != itWriteEnd; ++itWrite) {
        elementEventWriteHandler.Name = itWrite->second->GetName();
        // argument serialization
        streamBuffer.str("");
        serializer.Serialize(*(itWrite->second->GetArgumentPrototype()));
        elementEventWriteHandler.ArgumentPrototypeSerialized = streamBuffer.str();
        requiredInterfaceDescription.EventHandlersWrite.push_back(elementEventWriteHandler);
    }
}
