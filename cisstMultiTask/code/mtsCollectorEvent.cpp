// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-02-12
//
// Copyright (c) 2010-2026 Johns Hopkins University

#include <cisstMultiTask/mtsCollectorEvent.h>

#include <chrono>
#include <iostream>

#include <cisstCommon/cmnThrow.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstOSAbstraction/osaTime.h>


mtsCollectorEvent::CollectorEventVoid::CollectorEventVoid(const std::string & componentName,
                                                          const std::string & interfaceName,
                                                          const std::string & eventName,
                                                          size_t eventId,
                                                          mtsCollectorEvent * collector):
    ComponentName(componentName),
    InterfaceName(interfaceName),
    EventName(eventName),
    EventId(eventId),
    Collector(collector)
{
}


void mtsCollectorEvent::CollectorEventVoid::EventHandler(void)
{
    this->Collector->SaveEventVoid(this);
}


void mtsCollectorEvent::CollectorEventVoid::PrintHeader(std::ostream & outputStream, const CollectorFileFormat CMN_UNUSED(fileFormat))
{
    outputStream << "# TimeEventReceived" << this->Collector->Delimiter
                 << " Id: " << this->EventId
                 << " Event void: \"" << this->ComponentName << "::" << this->InterfaceName << "::" << this->EventName << "\""
                 << std::endl;
}


mtsCollectorEvent::CollectorEventWrite::CollectorEventWrite(const std::string & componentName,
                                                            const std::string & interfaceName,
                                                            const std::string & eventName,
                                                            size_t eventId,
                                                            mtsCollectorEvent * collector):
    ComponentName(componentName),
    InterfaceName(interfaceName),
    EventName(eventName),
    InterfaceRequired(0),
    ArgumentPrototype(0),
    EventId(eventId),
    Collector(collector)
{
}


void mtsCollectorEvent::CollectorEventWrite::EventHandler(const mtsGenericObject & payload)
{
    this->Collector->SaveEventWrite(this, payload);
}


void mtsCollectorEvent::CollectorEventWrite::PrintHeader(std::ostream & outputStream, const CollectorFileFormat CMN_UNUSED(fileFormat))
{
    CMN_ASSERT(this->ArgumentPrototype);
    outputStream << "# TimeEventReceived" << this->Collector->Delimiter
                 << " Id: " << this->EventId
                 << " Event write: \"" << this->ComponentName << "::" << this->InterfaceName << "::" << this->EventName
                 << "(" << this->ArgumentPrototype->Services()->GetName() << ")\"" << this->Collector->Delimiter;
    outputStream << this->ArgumentPrototype->SerializeDescription(this->Collector->Delimiter);
    outputStream << std::endl;
}


mtsCollectorEvent::mtsCollectorEvent(const std::string & collectorName,
                                     const CollectorFileFormat fileFormat):
    mtsCollectorBase(collectorName, fileFormat),
    ObservedComponents("ObservedComponents"),
    EventCounter(1),
    Collecting(false)
{
    this->SetOutputToDefault(fileFormat);
    this->ObservedComponents.SetOwner(*this);
}


mtsCollectorEvent::~mtsCollectorEvent() { }


bool mtsCollectorEvent::CheckCollectingStatus(void)
{
    // get the current time and check agains scheduled start/stop time
    const auto currentTime = std::chrono::steady_clock::now();
    if (this->Collecting) {
        // check if we have been collecting long enough to send a progress info (number of samples)
        if ((currentTime - this->TimeOfLastProgressEvent) >= this->TimeIntervalForProgressEvent) {
            this->ProgressEventTrigger(size_t(this->SampleCounterForEvent));
            this->SampleCounterForEvent = 0;
            this->TimeOfLastProgressEvent = currentTime;
        }
        // now check if we are supposed to stop
        if ((this->ScheduledStopTime.has_value()) // stop time is set
            && (currentTime >= this->ScheduledStopTime)) {
            this->SetCollecting(false, currentTime);
            this->Logger()->debug("CheckCollectingStatus: stopping collection at: {}",
                                  durationToSeconds(currentTime.time_since_epoch()));
        }
    } else {
        // we are not collecting yet, check if we should start
        if ((this->ScheduledStartTime.has_value())
            && (currentTime >= this->ScheduledStartTime)) {
            this->SetCollecting(true, currentTime);
            this->Logger()->debug("CheckCollectingStatus: starting collection at: {}",
                                  durationToSeconds(currentTime.time_since_epoch()));
        }
    }
    return this->Collecting;
}


mtsInterfaceRequired * mtsCollectorEvent::GetInterfaceRequiredFor(const mtsComponent * componentPointer,
                                                                  const mtsInterfaceProvided * interfacePointer)
{
    CMN_ASSERT(componentPointer);
    CMN_ASSERT(interfacePointer);
    // check if this component is already "registered"
    InterfacesRequiredMap * interfacesRequired = this->ObservedComponents.GetItem(componentPointer->GetName(), spdlog::level::debug);
    if (!interfacesRequired) {
        this->Logger()->debug("GetInterfaceRequiredFor: create required interfaces for component \"{}\"",
                              componentPointer->GetName());
        interfacesRequired = new InterfacesRequiredMap(componentPointer->GetName());
        interfacesRequired->SetOwner(*this);
        this->ObservedComponents.AddItem(componentPointer->GetName(), interfacesRequired);
    } else {
        this->Logger()->debug("GetInterfaceRequiredFor: found required interfaces for component \"{}\"",
                              componentPointer->GetName());
    }
    // check if the component already has the required interface needed
    mtsInterfaceRequired * interfaceRequired = interfacesRequired->GetItem(interfacePointer->GetName(), spdlog::level::debug);
    if (!interfaceRequired) {
        this->Logger()->debug("GetInterfaceRequiredFor: create required interface to collect events from interface \"{}\"",
                              interfacePointer->GetName());
        std::string interfaceRequiredName = componentPointer->GetName() + "::" + interfacePointer->GetName();
        interfaceRequired = this->AddInterfaceRequiredWithoutSystemEventHandlers(interfaceRequiredName);
        if (interfaceRequired) {
            interfacesRequired->AddItem(interfacePointer->GetName(), interfaceRequired);
            this->Logger()->debug("GetInterfaceRequiredFor: created required interface \"{}\"",
                                  interfaceRequiredName);
        } else {
            this->Logger()->error("GetInterfaceRequiredFor: failed to create required interface \"{}\"",
                                  interfaceRequiredName);
        }
    } else {
        this->Logger()->debug("GetInterfaceRequiredFor: found required interface for interface \"{}\"",
                              interfacePointer->GetName());
    }
    return interfaceRequired;
}


void mtsCollectorEvent::Startup(void)
{
    this->Logger()->debug("Startup() for collector \"{}\"", this->GetName());
    size_t index;
    CollectorEventWrite * collectorEvent;
    mtsCommandWriteBase * eventHandler;
    const mtsGenericObject * argumentPrototype;
    for (index = 0; index < this->EventsWrite.size(); index++) {
        collectorEvent = this->EventsWrite[index];
        CMN_ASSERT(collectorEvent->InterfaceRequired);
        eventHandler = collectorEvent->InterfaceRequired->GetEventHandlerWrite(collectorEvent->EventName);
        CMN_ASSERT(eventHandler);
        argumentPrototype = eventHandler->GetArgumentPrototype();
        CMN_ASSERT(argumentPrototype);
        collectorEvent->ArgumentPrototype = dynamic_cast<const mtsGenericObject *>(argumentPrototype->Services()->Create());
        CMN_ASSERT(collectorEvent->ArgumentPrototype);
    }
}


void mtsCollectorEvent::Run(void)
{
    this->Logger()->debug("Run for collector \"{}\"", this->GetName());
    ProcessQueuedCommands();
    ProcessQueuedEvents();
}


std::string mtsCollectorEvent::GetDefaultOutputName(void)
{
    std::string currentDateTime;
    osaGetDateTimeString(currentDateTime);
    std::string fileName =
        "EventCollection-" + this->GetName() + "-" + currentDateTime;
    return fileName;
}


mtsComponent * mtsCollectorEvent::CheckComponent(const std::string & componentName) const
{
    // todo, replace with GetComponent when available
    mtsComponent * componentPointer = GetManagerComponentServices()->ComponentGet(componentName);
    if (!componentPointer) {
        this->Logger()->error("component \"{}\" not found in component manager for collector \"{}\". Available components {}",
                              componentName, this->GetName(),
                              cmnDataVectorHumanReadable(GetManagerComponentServices()->GetNamesOfComponents()));
    }
    return componentPointer;
}


mtsInterfaceProvided * mtsCollectorEvent::CheckInterface(const mtsComponent * componentPointer,
                                                         const std::string & interfaceName) const
{
    CMN_ASSERT(componentPointer);
    mtsInterfaceProvided * interfacePointer = componentPointer->GetInterfaceProvided(interfaceName);
    if (!interfacePointer) {
        this->Logger()->error("interface \"{}\" not found in component \"{}\" for collector \"{}\".  Available interfaces {}",
                              interfaceName, componentPointer->GetName(), this->GetName(),
                              cmnDataVectorHumanReadable(componentPointer->GetNamesOfInterfacesProvided()));
    }
    return interfacePointer;
}


bool mtsCollectorEvent::AddObservedComponent(const std::string & componentName)
{
    // check if the component exists
    mtsComponent * componentPointer = this->CheckComponent(componentName);
    if (!componentPointer) {
        return false;
    }
    return this->AddObservedComponent(componentPointer);
}


bool mtsCollectorEvent::AddObservedComponent(const mtsComponent * componentPointer)
{
    CMN_ASSERT(componentPointer);
    // check if this task has already been connected
    if (this->ConnectedFlag) {
        this->Logger()->error("AddObservedComponent: collector \"{}\" is already connected, you cannot add an observed component",
                              this->GetName());
        return false;
    }
    this->Logger()->debug("AddObservedComponent: adding component \"{}\"",
                          componentPointer->GetName());
    // get all provided interface names
    typedef std::vector<std::string> VectorOfNames;
    typedef VectorOfNames::const_iterator NameIterator;
    VectorOfNames providedInterfaces = componentPointer->GetNamesOfInterfacesProvided();
    const NameIterator end = providedInterfaces.end();
    mtsInterfaceProvided * interfacePointer;
    NameIterator iterator;
    for (iterator = providedInterfaces.begin();
         iterator != end;
         ++iterator) {
        interfacePointer = componentPointer->GetInterfaceProvided(*iterator);
        this->AddObservedInterface(componentPointer, interfacePointer);
    }
    return true;
}


bool mtsCollectorEvent::AddObservedInterface(const std::string & componentName,
                                             const std::string & interfaceName)
{
    // check if the component exists
    mtsComponent * componentPointer = this->CheckComponent(componentName);
    if (!componentPointer) {
        return false;
    }
    // check if the interface exists
    mtsInterfaceProvided * interfacePointer = this->CheckInterface(componentPointer, interfaceName);
    if (!interfacePointer) {
        return false;
    }
    return this->AddObservedInterface(componentPointer, interfacePointer);
}


bool mtsCollectorEvent::AddObservedInterface(const mtsComponent * componentPointer,
                                             const mtsInterfaceProvided * interfacePointer)
{
    // check if this task has already been connected
    if (this->ConnectedFlag) {
        this->Logger()->error("AddObservedInterface: collector \"{}\" is already connected, you cannot add an observed interface",
                              this->GetName());
        return false;
    }
    CMN_ASSERT(componentPointer);
    CMN_ASSERT(interfacePointer);
    this->Logger()->debug("AddObservedInterface: adding interface \"{}.{}\"",
                          componentPointer->GetName(), interfacePointer->GetName());
    // get all event names
    typedef std::vector<std::string> VectorOfNames;
    typedef VectorOfNames::const_iterator NameIterator;
    // void events
    VectorOfNames eventNames = interfacePointer->GetNamesOfEventsVoid();
    const NameIterator endVoid = eventNames.end();
    NameIterator iterator;
    for (iterator = eventNames.begin();
         iterator != endVoid;
         ++iterator) {
        this->AddObservedEventVoid(componentPointer, interfacePointer, *iterator);
    }
    // write events
    eventNames = interfacePointer->GetNamesOfEventsWrite();
    const NameIterator endWrite = eventNames.end();
    for (iterator = eventNames.begin();
         iterator != endWrite;
         ++iterator) {
        this->AddObservedEventWrite(componentPointer, interfacePointer, *iterator);
    }
    return true;
}


bool mtsCollectorEvent::AddObservedEventVoid(const std::string & componentName,
                                             const std::string & interfaceName,
                                             const std::string & eventName)
{
    // check if the component exists
    mtsComponent * componentPointer = this->CheckComponent(componentName);
    if (!componentPointer) {
        return false;
    }
    // check if the interface exists
    mtsInterfaceProvided * interfacePointer = this->CheckInterface(componentPointer, interfaceName);
    if (!interfacePointer) {
        return false;
    }
    return this->AddObservedEventVoid(componentPointer, interfacePointer, eventName);
}


bool mtsCollectorEvent::AddObservedEventWrite(const std::string & componentName,
                                              const std::string & interfaceName,
                                              const std::string & eventName)
{
    // check if the component exists
    mtsComponent * componentPointer = this->CheckComponent(componentName);
    if (!componentPointer) {
        return false;
    }
    // check if the interface exists
    mtsInterfaceProvided * interfacePointer = this->CheckInterface(componentPointer, interfaceName);
    if (!interfacePointer) {
        return false;
    }
    return this->AddObservedEventWrite(componentPointer, interfacePointer, eventName);
}


bool mtsCollectorEvent::AddObservedEventVoid(const mtsComponent * componentPointer,
                                             const mtsInterfaceProvided * interfacePointer,
                                             const std::string & eventName)
{
    // check if this task has already been connected
    if (this->ConnectedFlag) {
        this->Logger()->error("AddObservedEventVoid: collector \"{}\" is already connected, you cannot add an observed event",
                              this->GetName());
        return false;
    }
    CMN_ASSERT(componentPointer);
    CMN_ASSERT(interfacePointer);
    const auto events = interfacePointer->GetNamesOfEventsVoid();
    const auto found = std::find(events.begin(), events.end(), eventName);
    if (found == events.end()) {
        this->Logger()->error("AddObservedEventVoid: can't find event {} for component {}, interface {}.  Available events {}",
                              eventName, componentPointer->GetName(), interfacePointer->GetName(),
                              cmnDataVectorHumanReadable(events));
        return false;
    }
    this->Logger()->debug("AddObservedEventVoid: adding event     \"{}.{}.{}\"", // extra spaces added for alignment
                          componentPointer->GetName(), interfacePointer->GetName(), eventName);
    // create a CollectorEventvoid object
    CollectorEventVoid * collector = new CollectorEventVoid(componentPointer->GetName(), interfacePointer->GetName(), eventName,
                                                            this->EventCounter, this);
    this->EventsVoid.push_back(collector);
    this->EventCounter++;
    // get the required interface to add an observer
    mtsInterfaceRequired * interfaceRequired = GetInterfaceRequiredFor(componentPointer, interfacePointer);
    interfaceRequired->AddEventHandlerVoid(&CollectorEventVoid::EventHandler, collector, eventName);
    return true;
}


bool mtsCollectorEvent::AddObservedEventWrite(const mtsComponent * componentPointer,
                                              const mtsInterfaceProvided * interfacePointer,
                                              const std::string & eventName)
{
    // check if this task has already been connected
    if (this->ConnectedFlag) {
        this->Logger()->error("AddObservedEventWrite: collector \"{}\" is already connected, you cannot add an observed event",
                              this->GetName());
        return false;
    }
    CMN_ASSERT(componentPointer);
    CMN_ASSERT(interfacePointer);
    const auto events = interfacePointer->GetNamesOfEventsWrite();
    const auto found = std::find(events.begin(), events.end(), eventName);
    if (found == events.end()) {
        this->Logger()->error("AddObservedEventWrite: can't find event {} for component {}, interface {}.  Available events {}",
                              eventName, componentPointer->GetName(), interfacePointer->GetName(),
                              cmnDataVectorHumanReadable(events));
        return false;
    }
    this->Logger()->debug("AddObservedEventWrite: adding event    \"{}.{}.{}\"", // extra spaces added for alignment
                          componentPointer->GetName(), interfacePointer->GetName(), eventName);
    // create a CollectorEventWrite object
    CollectorEventWrite * collector = new CollectorEventWrite(componentPointer->GetName(), interfacePointer->GetName(), eventName,
                                                              this->EventCounter, this);
    this->EventsWrite.push_back(collector);
    this->EventCounter++;
    // get the required interface to add an observer
    mtsInterfaceRequired * interfaceRequired = GetInterfaceRequiredFor(componentPointer, interfacePointer);
    interfaceRequired->AddEventHandlerWriteGeneric(&CollectorEventWrite::EventHandler, collector, eventName);
    // collector needs to have the required interface to find out the argument prototype at Startup
    collector->InterfaceRequired = interfaceRequired;
    return true;
}


bool mtsCollectorEvent::Connect(void)
{
    // iterate all components and interfaces to connect all
    const ComponentsMap::const_iterator endComponents = this->ObservedComponents.end();
    ComponentsMap::const_iterator iterComponents;
    InterfacesRequiredMap::const_iterator endInterfaces, iterInterfaces;
    for (iterComponents = this->ObservedComponents.begin();
         iterComponents != endComponents;
         iterComponents++) {
        // iterComponents->first is the component name
        // iterComponents->second is a map of interfaces
        endInterfaces = iterComponents->second->end();
        for (iterInterfaces = iterComponents->second->begin();
             iterInterfaces != endInterfaces;
             iterInterfaces++) {
            this->Logger()->debug("Connect: connecting required interface \"{}::{}\" to \"{}::{}\"",
                                  this->GetName(), iterInterfaces->second->GetName(),
                                  iterComponents->first, iterInterfaces->first);
            if (GetManagerComponentServices()->Connect(this->GetName(), iterInterfaces->second->GetName(),
                                                       iterComponents->first, iterInterfaces->first)) {
                this->Logger()->error("Connect: connect failed for required interface \"{}::{}\" to \"{}::{}\"",
                                      this->GetName(), iterInterfaces->second->GetName(),
                                      iterComponents->first, iterInterfaces->first);
                return false;
            }
        }
    }
    this->ConnectedFlag = true;
    return true;
}


void mtsCollectorEvent::SaveEventVoid(const CollectorEventVoid * event)
{
    // check if collection is turned on
    if (this->CheckCollectingStatus()) {
        // if this method is called for the first time, print out some information.
        if (this->FirstRunningFlag) {
            this->OpenFileIfNeeded();
            this->PrintHeader(this->FileFormat);
        }
        *(this->OutputStream) << durationToSeconds(std::chrono::steady_clock::now().time_since_epoch())
                              << this->Delimiter << event->EventId << std::endl;
        this->SampleCounter++;
        this->SampleCounterForEvent++;
    }
}


void mtsCollectorEvent::SaveEventWrite(const CollectorEventWrite * event, const mtsGenericObject & payload)
{
    // check if collection is turned on
    if (this->CheckCollectingStatus()) {
        // if this method is called for the first time, print out some information.
        if (this->FirstRunningFlag) {
            this->OpenFileIfNeeded();
            this->PrintHeader(this->FileFormat);
        }
        *(this->OutputStream) << durationToSeconds(std::chrono::steady_clock::now().time_since_epoch())
                              << this->Delimiter << event->EventId << this->Delimiter;
        payload.SerializeText(*(this->OutputStream), this->Delimiter);
        *(this->OutputStream) << std::endl;
        this->SampleCounter++;
        this->SampleCounterForEvent++;
    }
}


void mtsCollectorEvent::PrintHeader(const CollectorFileFormat & fileFormat)
{
    std::string currentDateTime;
    osaGetDateTimeString(currentDateTime);

    if (this->OutputStream) {
        // Print out some information on the state table.

        // All lines in the header should be preceded by '#' which represents
        // the line contains header information rather than collected data.
        *(this->OutputStream) << "# Date & time        : " << currentDateTime << std::endl;
        *(this->OutputStream) << "# Total event count : " << (this->EventCounter - 1) << std::endl;
        *(this->OutputStream) << "# Data format        : ";
        if (fileFormat == COLLECTOR_FILE_FORMAT_PLAIN_TEXT) {
            *(this->OutputStream) << "Text";
        } else if (fileFormat == COLLECTOR_FILE_FORMAT_CSV) {
            *(this->OutputStream) << "Text (CSV)";
        } else {
            *(this->OutputStream) << "Binary";
        }
        *(this->OutputStream) << std::endl;
        *(this->OutputStream) << "#" << std::endl;

        size_t index;
        for (index = 0; index < this->EventsVoid.size(); index++) {
            (this->EventsVoid[index])->PrintHeader(*(this->OutputStream), fileFormat);
        }
        for (index = 0; index < this->EventsWrite.size(); index++) {
            (this->EventsWrite[index])->PrintHeader(*(this->OutputStream), fileFormat);
        }

        // In case of using binary format
        if (fileFormat == COLLECTOR_FILE_FORMAT_BINARY) {
            this->Logger()->error("PrintHeader: binary format not supported yet");
        }
    } else {
        this->Logger()->error("PrintHeader: output stream for collector \"{}\" is not available.",
                              this->GetName());
    }
    this->FirstRunningFlag = false;
}


void mtsCollectorEvent::StartCollection(double delay)
{
    const auto currentTime = std::chrono::steady_clock::now();
    if (delay == 0.0) {
        this->SetCollecting(true, currentTime);
        this->Logger()->debug("StartCollection: starting collection now ({})",
                              durationToSeconds(currentTime.time_since_epoch()));
    } else {
        const std::chrono::duration<double> delay_d(delay);
        const auto delay_t = std::chrono::duration_cast<std::chrono::steady_clock::duration>(delay_d);
        this->ScheduledStartTime = currentTime + delay_t;

        const auto relative_start = ScheduledStartTime->time_since_epoch();
        this->Logger()->debug("StartCollection: collection scheduled to start at {}",
                              durationToSeconds(relative_start));
    }
}


void mtsCollectorEvent::StopCollection(double delay)
{
    const auto currentTime = std::chrono::steady_clock::now();
    if (delay == 0.0) {
        this->SetCollecting(false, currentTime);
        this->Logger()->debug("StopCollection: stopping collection now ({})",
                              durationToSeconds(currentTime.time_since_epoch()));
    } else {
        const std::chrono::duration<double> delay_d(delay);
        const auto delay_t = std::chrono::duration_cast<std::chrono::steady_clock::duration>(delay_d);
        this->ScheduledStopTime = currentTime + delay_t;

        const auto relative_stop = ScheduledStopTime->time_since_epoch();
        this->Logger()->debug("StopCollection: collection scheduled to stop at {}",
                              durationToSeconds(relative_stop));
    }
}


void mtsCollectorEvent::SetCollecting(bool collecting, std::chrono::steady_clock::time_point currentTime)
{
    this->Collecting = collecting;
    if (this->Collecting) {
        // start collecting
        this->CollectionStartedEventTrigger(true);
        this->ScheduledStartTime = std::nullopt;
        this->TimeOfLastProgressEvent = currentTime;
    } else {
        // stop collecting
        this->ProgressEventTrigger(size_t(this->SampleCounterForEvent));
        this->CollectionStartedEventTrigger(false);
        this->ScheduledStopTime = std::nullopt;
        this->SampleCounterForEvent = 0;
    }
}
