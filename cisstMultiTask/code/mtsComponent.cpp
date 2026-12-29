// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet, Min Yang Jung
// Created on: 2004-04-30
//
// Copyright (c) 2004-2026 Johns Hopkins University

#include <istream>
#include <iterator>

#include <spdlog/sinks/basic_file_sink.h>

#include <cisstMultiTask/mtsComponent.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsManagerComponentBase.h>
#include <cisstMultiTask/mtsManagerComponentServices.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsParameterTypes.h>
#include <cisstOSAbstraction/osaTime.h>


mtsComponent::mtsComponent(const std::string & componentName):
    Name(componentName),
    InterfacesProvided("InterfacesProvided"),
    InterfacesRequired("InterfacesRequired"),
    StateTables("StateTables")

{
    Initialize();
}


mtsComponent::mtsComponent(void):
    InterfacesProvided("InterfacesProvided"),
    InterfacesRequired("InterfacesRequired"),
    StateTables("StateTables")
{
    Initialize();
}

void mtsComponent::Initialize(void)
{
    UseSeparateLogFileFlag = false;
    ForwardSeparateLogToDefault = true;
    SeparateLogFileSink.reset();
    m_logger = cmnLog::GetLogger(this->Name.empty() ? "mtsComponent" : this->Name);

    ManagerComponentServices = 0;

    InterfacesProvided.SetOwner(*this);
    InterfacesRequired.SetOwner(*this);
    this->StateTables.SetOwner(*this);

    InterfaceProvidedToManager = 0;

    ReplayMode = false;
}


mtsComponent::mtsComponent(const mtsComponent & other):
    cmnRegisteredObject(other)
{
    cmnThrow("Class mtsComponent: copy constructor for mtsComponent should never be called");
}


mtsComponent::~mtsComponent()
{
    KillSeparateLogFile();

    if (ManagerComponentServices) {
        delete ManagerComponentServices;
    }
}


void mtsComponent::ConfigureJSON(const Json::Value & configuration)
{
    const Json::Value jsonLog = configuration["log"];
    if (!jsonLog.empty()) {
        const Json::Value jsonLevel = !jsonLog["level"].empty() ? jsonLog["level"] : jsonLog["allow"];
        if (!jsonLevel.empty()) {
            const std::string levelStr = jsonLevel.asString();
            if ((levelStr == "none") || (levelStr == "off")) {
                this->Logger()->set_level(spdlog::level::off);
            } else if (levelStr == "critical") {
                this->Logger()->set_level(spdlog::level::critical);
            } else if ((levelStr == "errors") || (levelStr == "error") || (levelStr == "err")) {
                this->Logger()->set_level(spdlog::level::err);
            } else if ((levelStr == "errors-and-warnings") || (levelStr == "warn") || (levelStr == "warning")) {
                this->Logger()->set_level(spdlog::level::warn);
            } else if ((levelStr == "verbose") || (levelStr == "info")) {
                this->Logger()->set_level(spdlog::level::info);
            } else if (levelStr == "debug") {
                this->Logger()->set_level(spdlog::level::debug);
            } else if ((levelStr == "all") || (levelStr == "trace")) {
                this->Logger()->set_level(spdlog::level::trace);
            } else {
                this->Logger()->error("ConfigureJSON: failed to configure \"{}\", \"log\":\"level\" (or \"allow\") must be one of: off, critical, error, warn, info, debug, trace (or legacy none, errors, errors-and-warnings, verbose, all). Found: \"{}\"",
                                      this->GetName(), levelStr);
            }
        }
        const Json::Value jsonSeparateFile = jsonLog["separate-file"];
        if (!jsonSeparateFile.empty()) {
            if (jsonSeparateFile.isBool()) {
                if (jsonSeparateFile.asBool()) {
                    UseSeparateLogFileDefaultWithDate();
                }
            } else if (jsonSeparateFile.isString()) {
                UseSeparateLogFile(jsonSeparateFile.asString());
            }
        }
    }
}


const std::string & mtsComponent::GetName(void) const
{
    return this->Name;
}


void mtsComponent::GetName(std::string & placeHolder) const
{
    placeHolder = this->Name;
}


void mtsComponent::AddTag(const std::string & tag)
{
    if (mtsManagerLocal::GetInstance()->IsValidComponentTag(tag)) {
        this->mTags.insert(tag);
    } else {
        this->Logger()->error("AddTag: {} is not a valid component tag for component \"{}\". Use mtsManagerLocal::AddValidComponentTag to register it.",
                              tag, this->GetName());
    }
}


const std::set<std::string> & mtsComponent::GetTags(void) const
{
    return this->mTags;
}


void mtsComponent::SetName(const std::string & componentName)
{
    this->Name = componentName;
    const std::string loggerName = this->Name.empty() ? "mtsComponent" : this->Name;
    if (this->UseSeparateLogFileFlag && this->SeparateLogFileSink) {
        const auto level = this->m_logger ? this->m_logger->level() : cmnLog::GetLevel();
        std::vector<spdlog::sink_ptr> sinks;
        sinks.push_back(this->SeparateLogFileSink);
        if (this->ForwardSeparateLogToDefault) {
            sinks.push_back(cmnLog::GetDistSink());
        }
        spdlog::drop(loggerName);
        this->m_logger = std::make_shared<spdlog::logger>(loggerName, sinks.begin(), sinks.end());
        this->m_logger->set_level(level);
        this->m_logger->flush_on(spdlog::level::err);
        spdlog::register_logger(this->m_logger);
    } else {
        this->m_logger = cmnLog::GetLogger(loggerName);
    }
}


void mtsComponent::Create(void)
{
    this->Logger()->debug("Create: default create method for component \"{}\"", this->GetName());
    this->State = mtsComponentState::READY;
}


bool mtsComponent::CreateAndWait(double timeoutInSeconds)
{
    this->Create();
    return this->WaitForState(mtsComponentState::READY, timeoutInSeconds);
}


void mtsComponent::Start(void)
{
    this->Logger()->debug("Start: default start method for component \"{}\"", this->GetName());
    this->Startup();
    this->State = mtsComponentState::ACTIVE;
}


bool mtsComponent::StartAndWait(double timeoutInSeconds)
{
    this->Start();
    return this->WaitForState(mtsComponentState::ACTIVE, timeoutInSeconds);
}


void mtsComponent::Suspend(void)
{
    this->Logger()->debug("Suspend: default suspend method for component \"{}\"", this->GetName());
    this->State = mtsComponentState::READY;
}


void mtsComponent::Kill(void)
{
    this->Logger()->debug("Kill: default kill method for component \"{}\"", this->GetName());
    this->Cleanup();
    this->State = mtsComponentState::FINISHED;
}


bool mtsComponent::KillAndWait(double timeoutInSeconds)
{
    this->Kill();
    return this->WaitForState(mtsComponentState::FINISHED, timeoutInSeconds);
}


void mtsComponent::Configure(const std::string & CMN_UNUSED(filename))
{
    this->Logger()->debug("Configure: default configure method for component \"{}\"", this->GetName());
}


std::vector<std::string> mtsComponent::GetNamesOfInterfacesProvided(void) const
{
    return InterfacesProvided.GetNames();
}


bool mtsComponent::InterfaceExists(const std::string & interfaceName, spdlog::level::level_enum level) const
{
    if (this->InterfacesProvided.FindItem(interfaceName)) {
        if (level != spdlog::level::off) {
            this->Logger()->log(level, "InterfaceExists: found a provided interface with name \"{}\"", interfaceName);
        }
        return true;
    }
    if (this->InterfacesRequired.FindItem(interfaceName)) {
        if (level != spdlog::level::off) {
            this->Logger()->log(level, "InterfaceExists: found a required interface with name \"{}\"", interfaceName);
        }
        return true;
    }
    return false;
}


mtsInterfaceProvided * mtsComponent::AddInterfaceProvided(const std::string & interfaceProvidedName,
                                                          mtsInterfaceQueueingPolicy queueingPolicy)
{
    mtsInterfaceProvided * interfaceProvided =
        this->AddInterfaceProvidedWithoutSystemEvents(interfaceProvidedName,
                                                      queueingPolicy);
    if (interfaceProvided) {
        interfaceProvided->AddSystemEvents();
    }
    return interfaceProvided;
}


mtsInterfaceProvided * mtsComponent::AddInterfaceProvidedWithoutSystemEvents(const std::string & interfaceProvidedName,
                                                                             mtsInterfaceQueueingPolicy queueingPolicy)
{
    if (this->InterfacesProvided.FindItem(interfaceProvidedName)) {
        this->Logger()->error("AddInterfaceProvided: component {} already has an interface named \"{}\"",
                              this->GetName(), interfaceProvidedName);
        return 0;
    }
    mtsInterfaceProvided * interfaceProvided;
    if ((queueingPolicy == MTS_COMPONENT_POLICY)
        || (queueingPolicy == MTS_COMMANDS_SHOULD_NOT_BE_QUEUED)) {
        interfaceProvided = new mtsInterfaceProvided(interfaceProvidedName, this, MTS_COMMANDS_SHOULD_NOT_BE_QUEUED, 0);
    } else {
        this->Logger()->warn("AddInterfaceProvided: adding provided interface \"{}\" with policy MTS_COMMANDS_SHOULD_BE_QUEUED to component \"{}\", make sure you call ProcessQueuedCommands to empty the queues",
                             interfaceProvidedName, this->GetName());
        interfaceProvided = new mtsInterfaceProvided(interfaceProvidedName, this, MTS_COMMANDS_SHOULD_BE_QUEUED, 0);
    }
    if (interfaceProvided) {
        if (InterfacesProvided.AddItem(interfaceProvidedName, interfaceProvided, spdlog::level::err)) {
            return interfaceProvided;
        }
        this->Logger()->error("AddInterfaceProvided: component {} unable to add interface \"{}\"",
                              this->GetName(), interfaceProvidedName);
        delete interfaceProvided;
        return 0;
    }
    this->Logger()->error("AddInterfaceProvided: component {} unable to create interface \"{}\"",
                          this->GetName(), interfaceProvidedName);
    return 0;
}


mtsInterfaceProvided *
mtsComponent::GetInterfaceProvided(const std::string & interfaceProvidedName) const
{
    return InterfacesProvided.GetItem(interfaceProvidedName, spdlog::level::debug);
}


size_t mtsComponent::GetNumberOfInterfacesProvided(void) const
{
    return InterfacesProvided.size();
}


bool mtsComponent::RemoveInterfaceProvided(const std::string & interfaceProvidedName)
{
    mtsInterfaceProvided * interfaceProvided = GetInterfaceProvided(interfaceProvidedName);
    if (!interfaceProvided) {
        this->Logger()->error("RemoveInterfaceProvided: no provided interface found: \"{}\"", interfaceProvidedName);
        return false;
    }
    int userCount = interfaceProvided->GetNumberOfEndUsers();
    if (userCount > 0) {
        this->Logger()->error("RemoveInterfaceProvided: cannot remove interface because it is connected to {} required interfaces", userCount);
        return false;
    }
    if (!InterfacesProvided.RemoveItem(interfaceProvidedName)) {
        this->Logger()->error("RemoveInterfaceProvided: failed to remove interface \"{}\"", interfaceProvidedName);
        return false;
    }

    delete interfaceProvided;
    this->Logger()->debug("RemoveInterfaceProvided: removed provided interface \"{}\"", interfaceProvidedName);
    return true;
}


mtsInterfaceRequired *
mtsComponent::GetInterfaceRequired(const std::string & interfaceRequiredName)
{
    return InterfacesRequired.GetItem(interfaceRequiredName, spdlog::level::debug);
}


size_t mtsComponent::GetNumberOfInterfacesRequired(void) const
{
    return InterfacesRequired.size();
}


bool mtsComponent::RemoveInterfaceRequired(const std::string & interfaceRequiredName)
{
    std::string interface_name = interfaceRequiredName; // copy for after we delete the interface
    mtsInterfaceRequired * interfaceRequired = GetInterfaceRequired(interface_name);
    if (!interfaceRequired) {
        this->Logger()->error("RemoveInterfaceRequired: no required interface found: \"{}\"", interface_name);
        return false;
    }
    const mtsInterfaceProvided * connectedInterface = interfaceRequired->GetConnectedInterface();
    if (connectedInterface) {
        this->Logger()->error("RemoveInterfaceRequired: cannot remove interface {} because it is connected to {}",
                              interface_name, connectedInterface->GetFullName());
        return false;
    }
    if (!InterfacesRequired.RemoveItem(interface_name)) {
        this->Logger()->warn("RemoveInterfaceRequired: failed to remove interface {}", interface_name);
        return false;
    }
    delete interfaceRequired;
    this->Logger()->debug("RemoveInterfaceRequired: removed required interface \"{}\"", interface_name);
    return true;
}

mtsInterfaceRequired * mtsComponent::AddInterfaceRequiredExisting(const std::string & interfaceRequiredName,
                                                                  mtsInterfaceRequired * interfaceRequired)
{
    if (this->InterfacesRequired.FindItem(interfaceRequiredName)) {
        this->Logger()->error("AddInterfaceRequired: component {} already has an interface named \"{}\"",
                              this->GetName(), interfaceRequiredName);
        return 0;
    }
    if (InterfacesRequired.AddItem(interfaceRequiredName, interfaceRequired)) {
        return interfaceRequired;
    }
    return 0;
}


mtsInterfaceRequired * mtsComponent::AddInterfaceRequiredUsingMailbox(const std::string & interfaceRequiredName,
                                                                      mtsMailBox * mailBox,
                                                                      mtsRequiredType required)
{
    if (this->InterfacesRequired.FindItem(interfaceRequiredName)) {
        this->Logger()->error("AddInterfaceRequired: component {} already has an interface named \"{}\"",
                              this->GetName(), interfaceRequiredName);
        return 0;
    }
    mtsInterfaceRequired * interfaceRequired = new mtsInterfaceRequired(interfaceRequiredName, this, mailBox, required);
    if (interfaceRequired) {
        if (InterfacesRequired.AddItem(interfaceRequiredName, interfaceRequired)) {
            return interfaceRequired;
        }
        this->Logger()->error("AddInterfaceRequired: unable to add interface \"{}\"", interfaceRequiredName);
        delete interfaceRequired;
    } else {
        this->Logger()->error("AddInterfaceRequired: unable to create interface for \"{}\"", interfaceRequiredName);
    }
    return 0;
}


mtsInterfaceRequired * mtsComponent::AddInterfaceRequired(const std::string & interfaceRequiredName,
                                                          mtsRequiredType required)
{
    if (this->InterfacesRequired.FindItem(interfaceRequiredName)) {
        this->Logger()->error("AddInterfaceRequired: component {} already has an interface named \"{}\"",
                              this->GetName(), interfaceRequiredName);
        return 0;
    }
    mtsInterfaceRequired * interfaceRequired =
        this->AddInterfaceRequiredWithoutSystemEventHandlers(interfaceRequiredName,
                                                             required);
    if (interfaceRequired) {
        interfaceRequired->AddSystemEventHandlers();
    }
    return interfaceRequired;
}


mtsInterfaceRequired * mtsComponent::AddInterfaceRequiredWithoutSystemEventHandlers(const std::string & interfaceRequiredName,
                                                                                    mtsRequiredType required)
{
    // by default, no mailbox for base component, events are not queued
    return this->AddInterfaceRequiredUsingMailbox(interfaceRequiredName, 0, required);
}


std::vector<std::string> mtsComponent::GetNamesOfInterfacesRequired(void) const
{
    return InterfacesRequired.GetNames();
}


const mtsInterfaceProvided * mtsComponent::GetInterfaceProvidedFor(const std::string & interfaceRequiredName) {
    mtsInterfaceRequired * interfaceRequired =
        InterfacesRequired.GetItem(interfaceRequiredName, spdlog::level::debug);
    return interfaceRequired ? interfaceRequired->GetConnectedInterface() : 0;
}


mtsStateTable * mtsComponent::GetStateTable(const std::string & stateTableName)
{
    return this->StateTables.GetItem(stateTableName, spdlog::level::err);
}


bool mtsComponent::AddStateTable(mtsStateTable * existingStateTable, bool addInterfaceProvided)
{
    const std::string tableName = existingStateTable->GetName();
    const std::string interfaceName = "StateTable" + tableName;
    if (!this->StateTables.AddItem(tableName,
                                   existingStateTable,
                                   spdlog::level::err)) {
        this->Logger()->error("AddStateTable: can't add state table \"{}\" to task \"{}\"",
                              tableName, this->GetName());
        return false;
    }
    if (addInterfaceProvided) {
        mtsInterfaceProvided * providedInterface = this->AddInterfaceProvided(interfaceName);
        if (!providedInterface) {
            this->Logger()->error("AddStateTable: can't add provided interface \"{}\" to task \"{}\"",
                                  interfaceName, this->GetName());
            return false;
        }
        providedInterface->AddTag("State table");
        providedInterface->AddCommandWrite(&mtsStateTable::DataCollectionStart,
                                           existingStateTable,
                                           "StartCollection");
        providedInterface->AddCommandWrite(&mtsStateTable::DataCollectionStop,
                                           existingStateTable,
                                           "StopCollection");
        providedInterface->AddCommandRead(&mtsStateTable::GetIndexReader,
                                          existingStateTable,
                                          "GetIndexReader");
        providedInterface->AddEventWrite(existingStateTable->DataCollection.BatchReady,
                                         "BatchReady", mtsStateTable::IndexRange());
        providedInterface->AddEventVoid(existingStateTable->DataCollection.CollectionStarted,
                                        "CollectionStarted");
        providedInterface->AddEventWrite(existingStateTable->DataCollection.CollectionStopped,
                                         "CollectionStopped", size_t(0));
        providedInterface->AddEventWrite(existingStateTable->DataCollection.Progress,
                                         "Progress", size_t(0));
    }
    this->Logger()->debug("AddStateTable: added state table \"{}\" and corresponding interface \"{}\" to task \"{}\"",
                          tableName, interfaceName, this->GetName());
    return true;
}


// Execute all commands in the mailbox.  This is just a temporary implementation, where
// all commands in a mailbox are executed before moving on the next mailbox.  The final
// implementation will probably look at timestamps.  We may also want to pass in a
// parameter (enum) to set the mailbox processing policy.
size_t mtsComponent::ProcessMailBoxes(InterfacesProvidedMapType & interfaces)
{
    size_t numberOfCommands = 0;
    InterfacesProvidedMapType::iterator iterator = interfaces.begin();
    const InterfacesProvidedMapType::iterator end = interfaces.end();
    for (;
         iterator != end;
         ++iterator) {
        numberOfCommands += iterator->second->ProcessMailBoxes();
    }
    return numberOfCommands;
}


size_t mtsComponent::ProcessQueuedEvents(void) {
    InterfacesRequiredMapType::iterator iterator = InterfacesRequired.begin();
    const InterfacesRequiredMapType::iterator end = InterfacesRequired.end();
    size_t numberOfEvents = 0;
    for (;
         iterator != end;
         iterator++) {
        numberOfEvents += iterator->second->ProcessMailBoxes();
    }
    return numberOfEvents;
}


std::string mtsComponent::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "Component name: " << Name << std::endl;
    InterfacesProvided.ToStream(outputStream);
    InterfacesRequired.ToStream(outputStream);
    return outputStream.str();
}


void mtsComponent::UseSeparateLogFileDefault(bool forwardToLogger)
{
    std::string filename = this->GetName() + "-log.txt";
    this->UseSeparateLogFile(filename, forwardToLogger);
}


void mtsComponent::UseSeparateLogFileDefaultWithDate(bool forwardToLogger)
{
    std::string currentDateTime;
    osaGetDateTimeString(currentDateTime);
    std::string filename = this->GetName() + "-" + currentDateTime + "-log.txt";
    this->UseSeparateLogFile(filename, forwardToLogger);
}


const std::shared_ptr<spdlog::logger> & mtsComponent::Logger(void) const
{
    return this->m_logger;
}


void mtsComponent::UseSeparateLogFile(const std::string & filename, bool forwardToLogger)
{
    if (this->UseSeparateLogFileFlag) {
        this->Logger()->error("UseSeparateLogFile: flag already set for component \"{}\", no-op", this->GetName());
        return;
    }
    this->Logger()->debug("UseSeparateLogFile: called for component \"{}\"", this->GetName());
    try {
        auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename, true);
        fileSink->set_level(spdlog::level::trace);
        fileSink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%^%l%$] %v");
        this->SeparateLogFileSink = fileSink;
        this->ForwardSeparateLogToDefault = forwardToLogger;

        const std::string loggerName = this->Name.empty() ? "mtsComponent" : this->Name;
        const auto level = this->m_logger ? this->m_logger->level() : cmnLog::GetLevel();
        std::vector<spdlog::sink_ptr> sinks;
        sinks.push_back(fileSink);
        if (forwardToLogger) {
            sinks.push_back(cmnLog::GetDistSink());
        }
        spdlog::drop(loggerName);
        this->m_logger = std::make_shared<spdlog::logger>(loggerName, sinks.begin(), sinks.end());
        this->m_logger->set_level(level);
        this->m_logger->flush_on(spdlog::level::err);
        spdlog::register_logger(this->m_logger);
        this->UseSeparateLogFileFlag = true;
        this->Logger()->debug("UseSeparateLogFile: opened log file \"{}\" for component \"{}\"",
                              filename, this->GetName());
    } catch (const spdlog::spdlog_ex &) {
        this->Logger()->error("UseSeparateLogFile: can't open log file \"{}\" for component \"{}\"",
                              filename, this->GetName());
    }
}


void mtsComponent::KillSeparateLogFile(void)
{
    if (this->SeparateLogFileSink) {
        this->SeparateLogFileSink->flush();
        this->SeparateLogFileSink.reset();
    }
    this->UseSeparateLogFileFlag = false;
}


bool mtsComponent::AreAllInterfacesRequiredConnected(const bool log)
{
    // loop through the required interfaces and make sure they are all
    // connected. The method doesn't end if it finds an interface that
    // is not connected so it can log all un-connected interfaces.
    bool allConnected = true;
    InterfacesRequiredMapType::const_iterator requiredIterator = InterfacesRequired.begin();
    const mtsInterfaceProvided * connectedInterface;
    for (;
         requiredIterator != InterfacesRequired.end();
         requiredIterator++) {
        connectedInterface = requiredIterator->second->GetConnectedInterface();
        if (!connectedInterface) {
            if (requiredIterator->second->IsRequired() == MTS_REQUIRED) {
                if (log) {
                    this->Logger()->error("AreAllInterfacesRequiredConnected: component \"{}\", void pointer to required interface \"{}\" (not connected to provided)",
                                          this->GetName(), requiredIterator->first);
                    allConnected = false;
                } else {
                    // no log, we can just abort
                    return false;
                }
            }
            else if (log) {
                this->Logger()->info("AreAllInterfacesRequiredConnected: component \"{}\", void pointer to optional required interface \"{}\" (not connected to provided)",
                                     this->GetName(), requiredIterator->first);
            }
        }
    }
    return allConnected;
}


bool mtsComponent::IsRunning(void) const
{
    return (this->State == mtsComponentState::ACTIVE);
}


bool mtsComponent::IsStarted(void) const
{
    return (this->State >= mtsComponentState::READY);
}


bool mtsComponent::IsTerminated(void) const
{
    return (this->State == mtsComponentState::FINISHED);
}


bool mtsComponent::IsEndTask(void) const
{
    return (this->State >= mtsComponentState::FINISHING);
}


const mtsComponentState & mtsComponent::GetState(void) const
{
    return this->State;
}

void mtsComponent::GetState(mtsComponentState &state) const
{
    state = this->State;
}

bool mtsComponent::WaitForState(mtsComponentState desiredState, double timeout)
{
    if (timeout != 0.0) {
        this->Logger()->debug("WaitForState: called for component \"{}\" for state \"{}\" has no effect for mtsComponent",
                              this->GetName(), desiredState);
    }
    return true;
}

mtsInterfaceRequired * mtsComponent::EnableDynamicComponentManagement(void)
{
    // Extend internal required interface (to Manager Component) to include event handlers
    mtsInterfaceRequired * required = AddInterfaceRequired(mtsManagerComponentBase::GetNameOfInterfaceInternalRequired());
    if (!required) {
        this->Logger()->error("EnableDynamicComponentManagement: failed to add internal required interface to component \"{}\"",
                              GetName());
        return 0;
    } else {
        this->Logger()->debug("EnableDynamicComponentManagement: successfully added internal required interface");
    }

    // Check if manager component service object has already been created
    if (ManagerComponentServices) {
        this->Logger()->warn("EnableDynamicComponentManagement: redefine ManagerComponentServices object");
        delete ManagerComponentServices;
    }

    ManagerComponentServices = new mtsManagerComponentServices(required);
    ManagerComponentServices->InitializeInterfaceInternalRequired();

    this->Logger()->debug("EnableDynamicComponentManagement: successfully initialized dynamic component management services");

    return required;
}

bool mtsComponent::AddInterfaceInternal(const bool useManagerComponentServices)
{
    // Add required interface
    std::string interfaceName;
    if (useManagerComponentServices) {
        mtsInterfaceRequired * required = GetInterfaceRequired(mtsManagerComponentBase::GetNameOfInterfaceInternalRequired());
        if (!required) {
            this->Logger()->error("AddInterfaceInternal: dynamic component management service (1) is not properly initialized");
            return false;
        }
        if (!ManagerComponentServices) {
            this->Logger()->error("AddInterfaceInternal: dynamic component management service (2) is not properly initialized");
            return false;
        }
    }

    if (InterfaceProvidedToManager) {
        this->Logger()->warn("InterfaceProvidedToManager already initialized!");
        return true;
    }
    // Add provided interface (can't be done in constructor)
    interfaceName = mtsManagerComponentBase::GetNameOfInterfaceInternalProvided();
    mtsInterfaceProvided *provided = AddInterfaceProvided(interfaceName);
    if (!provided) {
        this->Logger()->error("AddInterfaceInternal: failed to add internal provided interface: {}", interfaceName);
        return false;
    }
    provided->AddTag("System");
    provided->AddCommandWriteReturn(&mtsComponent::InterfaceInternalCommands_GetEndUserInterface, this,
                                    mtsManagerComponentBase::CommandNames::GetEndUserInterface);
    provided->AddCommandWriteReturn(&mtsComponent::InterfaceInternalCommands_AddObserverList, this,
                                    mtsManagerComponentBase::CommandNames::AddObserverList);
    provided->AddCommandWriteReturn(&mtsComponent::InterfaceInternalCommands_RemoveEndUserInterface, this,
                                    mtsManagerComponentBase::CommandNames::RemoveEndUserInterface);
    provided->AddCommandWriteReturn(&mtsComponent::InterfaceInternalCommands_RemoveObserverList, this,
                                    mtsManagerComponentBase::CommandNames::RemoveObserverList);
    provided->AddEventWrite(EventGeneratorChangeState, mtsManagerComponentBase::EventNames::ChangeState,
                            mtsComponentStateChange());

    // Save this interface so that we can call it later (to process the mailboxes)
    InterfaceProvidedToManager = provided;

    return true;
}

const mtsManagerComponentServices *mtsComponent::GetManagerComponentServices(void) const
{
    if (ManagerComponentServices && ManagerComponentServices->IsConnected()) {
        return ManagerComponentServices;
    }
    else {
        this->Logger()->warn("{}: ManagerComponentServices not available, using mtsManagerLocal instead", GetName());
        return mtsManagerLocal::GetInstance()->GetManagerComponentServices();
    }
}

// Internal command
void mtsComponent::InterfaceInternalCommands_GetEndUserInterface(const mtsEndUserInterfaceArg & argin,
                                                                 mtsEndUserInterfaceArg & argout)
{
    CMN_ASSERT(argin.OriginalInterface);
    argout = argin;  // not really needed
    argout.EndUserInterface = 0;
    argout.EndUserInterface =
        reinterpret_cast<size_t>(reinterpret_cast<mtsInterfaceProvided*>(argin.OriginalInterface)
                                 ->GetEndUserInterface(argin.UserName));
}

void mtsComponent::InterfaceInternalCommands_AddObserverList(const mtsEventHandlerList & argin,
                                                             mtsEventHandlerList & argout)
{
    CMN_ASSERT(argin.Provided);
    argin.Provided->AddObserverList(argin, argout);
}

void mtsComponent::InterfaceInternalCommands_RemoveEndUserInterface(const mtsEndUserInterfaceArg & argin,
                                                                    mtsEndUserInterfaceArg & argout)
{
    CMN_ASSERT(argin.OriginalInterface);
    CMN_ASSERT(argin.EndUserInterface);
    argout = argin;  // not really needed
    mtsInterfaceProvided *original = reinterpret_cast<mtsInterfaceProvided*>(argin.OriginalInterface);
    mtsInterfaceProvided *endUser = reinterpret_cast<mtsInterfaceProvided*>(argin.EndUserInterface);
    argout.EndUserInterface = reinterpret_cast<size_t>(original->RemoveEndUserInterface(endUser, argin.UserName));
}

void mtsComponent::InterfaceInternalCommands_RemoveObserverList(const mtsEventHandlerList & argin,
                                                                mtsEventHandlerList & argout)
{
    CMN_ASSERT(argin.Provided);
    argin.Provided->RemoveObserverList(argin, argout);
}

bool mtsComponent::SetReplayMode(void) {
    if (!(this->State == mtsComponentState::CONSTRUCTED)) {
        this->Logger()->error("SetReplayMode: component \"{}\" failed to set replay mode.", GetName());
        return false;
    }
    this->ReplayMode = true;
    return true;
}

bool mtsComponent::SetReplayData(const std::string & stateTableName, const std::string & fileName) {
    if (!this->ReplayMode) {
        this->Logger()->error("SetReplayData: component \"{}\" not in replay mode.", GetName());
        return false;
    }

    // find state table and disable AutoAdvance
    mtsStateTable * stateTable = this->StateTables.GetItem(stateTableName);
    if (!stateTable) {
        this->Logger()->error("SetReplayData: component \"{}\", state table \"{}\" was not found.", GetName(), stateTableName);
        return false;
    }
    stateTable->SetAutomaticAdvance(false);

    // get number of columns, i.e. all elements in state table
    const size_t numberOfElements = stateTable->GetNumberOfElements();
    mtsGenericObject * data = 0;
    // make sure we don't overwrite timestamp when we will advance the state table
    for (size_t index = 0; index < numberOfElements;index++) {
        data = stateTable->GetStateVectorElement(index);
        data->SetAutomaticTimestamp(false);
    }

    std::ifstream input(fileName.c_str());
    if (!input.is_open()) {
        this->Logger()->error("SetReplayData: component \"{}\" unable to open file \"{}\".", GetName(), fileName);
        return false;
    }

    // code below is adapted from http://stackoverflow.com/questions/3482064/counting-the-number-of-lines-in-a-text-file/3482093#3482093
    // new lines will be skipped unless we stop it from happening:
    input.unsetf(std::ios_base::skipws);

    // count the newlines with an algorithm specialized for counting:
    size_t numberOfLines = std::count(std::istream_iterator<char>(input),
                                      std::istream_iterator<char>(),
                                      '\n');

    // return to the beginning of the file and restore whitespace skipping
    input.seekg(0);
    input.setf(std::ios_base::skipws);

    // resize state table and start loading data
    stateTable->SetSize(numberOfLines);
    for (size_t line = 0; line < numberOfLines; line++) {
        stateTable->Start();
        for (size_t index = 0; index < numberOfElements; index++) {
            data = stateTable->GetStateVectorElement(index);
            if (!data) {
                this->Logger()->error("SetReplayData: component \"{}\", state table \"{}\", failed to retrieve data element {}",
                                      GetName(), stateTableName, index);
                return false;
            }
            try {
                data->DeSerializeText(input);
            } catch (const std::runtime_error & error) {
                this->Logger()->error("SetReplayData: failed to read element {} on line {}: {}",
                                      index, line + 1, error.what());
                return false;
            }
            if (index != numberOfElements-1) {
                char c;
                input >> c;
                if( c != ',') {
                    this->Logger()->error("SetReplayData: component \"{}\", error parsing state table \"{}\" at line {}, element {}",
                                          GetName(), stateTableName, line, index);
                }
            }
        }
        stateTable->Advance();
        stateTable->ReplayAdvance();
    }
    return true;
}

bool mtsComponent::SetReplayTime(const double CMN_UNUSED(time)) {
    if (!this->ReplayMode) {
        this->Logger()->error("SetReplayTime: component \"{}\" not in replay mode.", GetName());
        return false;
    }
    return true;
}
