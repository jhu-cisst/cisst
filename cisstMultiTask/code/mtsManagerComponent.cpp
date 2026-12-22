// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Min Yang Jung, Anton Deguet
// Created on: 2010-08-29
//
// Copyright (c) 2010-2026 Johns Hopkins University

#include <algorithm>
#include <iterator>

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsConfig.h>
#include <cisstMultiTask/mtsManagerComponent.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsManagerComponentServices.h>
#include <cisstOSAbstraction/osaDynamicLoader.h>
#include <cisstOSAbstraction/osaSleep.h>

CMN_IMPLEMENT_SERVICES_DERIVED(mtsManagerComponent, mtsManagerComponentBase);

mtsManagerComponent::mtsManagerComponent()
    : mtsManagerComponentBase(mtsManagerComponentBase::ComponentNames::ManagerComponent),
      ComponentMap("ComponentMap"),
      InterfaceComponentFunctionMap("InterfaceComponentFunctionMap", true)
{
    this->mTags.clear();
    this->AddTag("System");
    ComponentMap.SetOwner(*this);
    InterfaceComponentFunctionMap.SetOwner(*this);

    // Add provided interface for dynamic component management
    AddInterfaceComponent();

    // Add this component to the map
    ComponentMap.AddItem(mtsManagerComponentBase::ComponentNames::ManagerComponent, this);
}

mtsManagerComponent::~mtsManagerComponent()
{
}

void mtsManagerComponent::Startup(void)
{
    this->Logger()->info("Manager Component starts");
}

void mtsManagerComponent::Run(void)
{
    mtsManagerComponentBase::Run();
}

void mtsManagerComponent::Cleanup(void)
{
}

std::string mtsManagerComponent::GetInterfaceUID(
    const std::string & componentName, const std::string & interfaceName)
{
    return componentName + ":" + interfaceName;
}

//***************************** Dynamic Component Management (provided interface) ***********************************

bool mtsManagerComponent::AddInterfaceComponent(void)
{
    // InterfaceComponent's required interface is not created here but is created
    // when a user component with internal interfaces connects to the manager
    // component.
    // See mtsManagerComponent::AddNewClientComponent() for the dynamic
    // creation of required interfaces.

    // Add provided interface to which InterfaceInternal's required interface connects.
    std::string interfaceName = mtsManagerComponentBase::GetNameOfInterfaceComponentProvided();
    // Return if provided interface already exists
    if (GetInterfaceProvided(interfaceName)) {
        return true;
    }
    mtsInterfaceProvided * provided = AddInterfaceProvided(interfaceName);
    if (!provided) {
        this->Logger()->error("{}{}", "AddInterfaceComponent: failed to add \"Component\" provided interface: ", interfaceName);
        return false;
    }

    //***************************** Component creation *********************************************
    provided->AddCommandWriteReturn(&mtsManagerComponent::ComponentCreate,
                                    this, mtsManagerComponentBase::CommandNames::ComponentCreate);
    provided->AddCommandWriteReturn(&mtsManagerComponent::ComponentAdd,
                                    this, mtsManagerComponentBase::CommandNames::ComponentAdd);
    provided->AddCommandWriteReturn(&mtsManagerComponent::ComponentRemove,
                                    this, mtsManagerComponentBase::CommandNames::ComponentRemove);
    provided->AddCommandQualifiedRead(&mtsManagerComponent::ComponentGet,
                              this, mtsManagerComponentBase::CommandNames::ComponentGet);
    provided->AddCommandWrite(&mtsManagerComponent::ComponentConfigure,
                              this, mtsManagerComponentBase::CommandNames::ComponentConfigure);
    //***************************** Component connection management *********************************
    provided->AddCommandWriteReturn(&mtsManagerComponent::ComponentConnect,
                                    this, mtsManagerComponentBase::CommandNames::ComponentConnect);
    provided->AddCommandWriteReturn(&mtsManagerComponent::ComponentDisconnect,
                                    this, mtsManagerComponentBase::CommandNames::ComponentDisconnect);
    //***************************** Component state management **************************************
    provided->AddCommandWrite(&mtsManagerComponent::ComponentStart,
                              this, mtsManagerComponentBase::CommandNames::ComponentStart);
    provided->AddCommandWrite(&mtsManagerComponent::ComponentStop,
                              this, mtsManagerComponentBase::CommandNames::ComponentStop);
    provided->AddCommandWrite(&mtsManagerComponent::ComponentResume,
                              this, mtsManagerComponentBase::CommandNames::ComponentResume);
    provided->AddCommandQualifiedRead(&mtsManagerComponent::ComponentGetState,
                                      this, mtsManagerComponentBase::CommandNames::ComponentGetState);
    //************************************* Dynamic loading *****************************************
    provided->AddCommandQualifiedRead(&mtsManagerComponent::LoadLibrary,
                                      this, mtsManagerComponentBase::CommandNames::LoadLibrary);
    //****************************** Getters ********************************************************
    provided->AddCommandRead(&mtsManagerComponent::GetNamesOfComponents,
                              this, mtsManagerComponentBase::CommandNames::GetNamesOfComponents);
    provided->AddCommandRead(&mtsManagerComponent::GetDescriptionsOfComponents,
                              this, mtsManagerComponentBase::CommandNames::GetDescriptionsOfComponents);
    provided->AddCommandQualifiedRead(&mtsManagerComponent::GetNamesOfInterfaces,
                              this, mtsManagerComponentBase::CommandNames::GetNamesOfInterfaces);
    provided->AddCommandQualifiedRead(&mtsManagerComponent::GetDescriptionsOfInterfaces,
                              this, mtsManagerComponentBase::CommandNames::GetDescriptionsOfInterfaces);
    provided->AddCommandRead(&mtsManagerComponent::GetListOfConnections,
                              this, mtsManagerComponentBase::CommandNames::GetListOfConnections);
    provided->AddCommandRead(&mtsManagerComponent::GetListOfComponentClasses,
                              this, mtsManagerComponentBase::CommandNames::GetListOfComponentClasses);
    provided->AddCommandQualifiedRead(&mtsManagerComponent::GetInterfaceProvidedDescription,
                                      this, mtsManagerComponentBase::CommandNames::GetInterfaceProvidedDescription);
    provided->AddCommandQualifiedRead(&mtsManagerComponent::GetInterfaceRequiredDescription,
                                      this, mtsManagerComponentBase::CommandNames::GetInterfaceRequiredDescription);

    provided->AddEventWrite(this->InterfaceComponentEvents_AddComponent,
                            mtsManagerComponentBase::EventNames::AddComponent, mtsDescriptionComponent());
    provided->AddEventWrite(this->InterfaceComponentEvents_RemoveComponent,
                            mtsManagerComponentBase::EventNames::RemoveComponent, mtsDescriptionComponent());
    provided->AddEventWrite(this->InterfaceComponentEvents_ChangeState,
                            mtsManagerComponentBase::EventNames::ChangeState, mtsComponentStateChange());
    provided->AddEventWrite(this->InterfaceComponentEvents_AddConnection,
                            mtsManagerComponentBase::EventNames::AddConnection, mtsDescriptionConnection());
    provided->AddEventWrite(this->InterfaceComponentEvents_RemoveConnection,
                            mtsManagerComponentBase::EventNames::RemoveConnection, mtsDescriptionConnection());

    this->Logger()->info("{}", "AddInterfaceComponent: successfully added \"Component\" interfaces");

    return true;
}


// Note that this dynamically creates a new component.  Do not confuse with mtsComponent::Create().
void mtsManagerComponent::ComponentCreate(const mtsDescriptionComponent & componentDescription, bool & result)
{
    result = false;
    // CreateComponentDynamically is in LCM so that it can be run in the caller's thread when needed.
    mtsManagerLocal * LCM = mtsManagerLocal::GetInstance();
    mtsComponent * newComponent = LCM->CreateComponentDynamically(componentDescription.ClassName,
                                                                  componentDescription.ComponentName,
                                                                  componentDescription.ConstructorArgSerialized);
    if (newComponent) {
        ComponentAdd(newComponent, result);
        if (result) {
            this->Logger()->info("{}: successfully created and added component: {}{}{}{}{}", GetName(), "\"", componentDescription.ComponentName, "\" of type \"", componentDescription.ClassName, "\"");
            result = true;
        }
        else {
            this->Logger()->error("{}: failed to add component: {}{}{}{}{}", GetName(), "\"", componentDescription.ComponentName, "\" of type \"", componentDescription.ClassName, "\"");
        }
    }
    else {
        this->Logger()->error("{}: failed to create component: {}{}{}{}{}", GetName(), "\"", componentDescription.ComponentName, "\" of type \"", componentDescription.ClassName, "\"");
    }
}

void mtsManagerComponent::ComponentAdd(const mtsComponentPointer & componentPtr, bool & result)
{
    result = false;
    mtsComponent * component = componentPtr.GetPointer();
    std::string componentName = component->GetName();

    // If component does not yet have a valid name, assign one now, based on the class
    // name and the pointer value (to ensure that name is unique).
    if (componentName.empty()) {
        componentName.assign(component->Services()->GetName());
        char buf[20];
        sprintf(buf, "_%p", component);
        componentName.append(buf);
        this->Logger()->debug("{}{}{}", "AddComponent: assigning name \"", componentName, "\"");
        component->SetName(componentName);
    }

    if (ComponentMap.FindItem(componentName)) {
        this->Logger()->error("{}{}{}", "AddComponent: component with name \"", componentName, "\" already exists");
        return;
    }

    // If dynamic component management is enabled
    if (component->GetInterfaceRequired(mtsManagerComponentBase::GetNameOfInterfaceInternalRequired())) {
        if (!mtsManagerComponentBase::IsManagerComponent(componentName)) {
            // Add internal provided and required interface for dynamic component management service
            // (except for LCM, which was already done, and MCS, for which it is not applicable)
            if (!component->AddInterfaceInternal(true)) {
                this->Logger()->error("{}{}", "AddComponent: failed to add \"Internal\" provided and required interfaces: ", componentName);
                return;
            }
        }
    }
    // If dynamic component management is not enabled
    else {
        // Add an internal provided interface.  This interface is connected to the
        // manager component and is used to inform it of the change of
        // the running state of this component (more features can be added later).
        if (!component->AddInterfaceInternal()) {
            this->Logger()->error("{}{}", "AddComponent: failed to add \"Internal\" provided interfaces: ", componentName);
            return;
        }
    }

    if (!ComponentMap.AddItem(componentName, component)) {
        this->Logger()->error("AddComponent: failed to add component to local component manager: {}", componentName);
        return;
    }

    // Connect user component's internal interface to the manager component.
    // That is, connect InterfaceInternal.Required to InterfaceComponent.Provided.
    // This enables user components to use dynamic component composition services
    // through cisstMultiTask's thread-safe command pattern.

    // Create InterfaceComponent's required interface which will be connected
    // to connect user component's InterfaceInternal's provided interface.
    if (!AddNewClientComponent(componentName)) {
        this->Logger()->error("ComponentAdd: failed to add InterfaceComponent's required interface to MCS: {}{}{}", "\"", componentName, "\"");
        return;
    }

    // Connect user component to the manager component.  If a component
    // has InterfaceInternal's required interface which provides dynamic
    // component control services, the required interface gets connected to
    // InterfaceComponent's provided interface.
    if (!ConnectToManagerComponent(componentName)) {
        this->Logger()->error("{}{}{}to MCS", "AddComponent: failed to connect component \"", componentName, "\" ");
        return;
    }

    this->Logger()->info("ComponentAdd: connected user component {}{}{}{}{}{}", "\"", componentName, "\" to manager component ", "\"", GetName(), "\"");

    this->Logger()->info("ComponentAdd: successfully added component: {}", componentName);
    mtsDescriptionComponent componentDesc(componentName, component->GetTags());
    InterfaceComponentEvents_AddComponent(componentDesc);
    result = true;
}

void mtsManagerComponent::ComponentRemove(const std::string & componentName, bool & result)
{
    result = false;
    if (mtsManagerComponentBase::IsManagerComponent(componentName)) {
        this->Logger()->info("ComponentRemove: ignoring manager component {}", componentName);
    }
    else {
        if (DisconnectFromManagerComponent(componentName)) {
            result = ComponentMap.RemoveItem(componentName);
            if (result) {
                mtsDescriptionComponent componentDesc(componentName);
                InterfaceComponentEvents_RemoveComponent(componentDesc);
            }
        }
    }
}

void mtsManagerComponent::ComponentGet(const std::string & componentName, mtsComponentPointer & componentPtr) const
{
    componentPtr.SetPointer(ComponentMap.GetItem(componentName));
}

void mtsManagerComponent::ComponentConfigure(const mtsDescriptionComponent & arg)
{
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (!component) {
        this->Logger()->error("ComponentConfigure - no component found: {}", arg.ComponentName);
        return;
    }

    // For now, using ConstructorArgSerialized field.
    component->Configure(arg.ConstructorArgSerialized);
}


void mtsManagerComponent::ComponentConnect(const mtsDescriptionConnection & arg, bool & result)
{
    result = ConnectInternal(arg.Client.ComponentName, arg.Client.InterfaceName,
                             arg.Server.ComponentName, arg.Server.InterfaceName,
                             arg.Requestor);
}


void mtsManagerComponent::ComponentDisconnect(const mtsDescriptionConnection & arg, bool & result)
{
    result = true;

    if (!GetComponent(arg.Client.ComponentName)) {
        result = false;
        this->Logger()->warn("ComponentDisconnect: did not find client component: {}", arg.Client.ComponentName);
    }
    if (!GetComponent(arg.Server.ComponentName)) {
        result = false;
        this->Logger()->warn("ComponentDisconnect: did not find server component: {}", arg.Server.ComponentName);
    }
    if (result) {
        if (DisconnectInternal(arg.Client.ComponentName, arg.Client.InterfaceName,
                               arg.Server.ComponentName, arg.Server.InterfaceName, arg.Requestor))
        {
            this->Logger()->info("ComponentDisconnect: successfully disconnected: {}", arg);
        }
        else {
            result = false;
            this->Logger()->warn("ComponentDisconnect: failed to disconnect: {}", arg);
        }
    }
}

void mtsManagerComponent::ComponentStart(const mtsComponentStatusControl & arg)
{
    // Check if command is for this component
    if (arg.ComponentName == this->GetName()) {
        this->Logger()->warn("ComponentStart for {} ignored.", arg.ComponentName);
        return;
    }
    this->Logger()->info("ComponentStart: starting component {} from MCS", arg.ComponentName);
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (component) {
        if (component->GetState() == mtsComponentState::CONSTRUCTED) {
            mtsTaskContinuous *task = dynamic_cast<mtsTaskContinuous *>(component);
            if (task->CreatesThread()) {
                // Start an internal thread (if needed)
                component->Create();
                // Wait for internal thread to be created
                osaSleep(arg.DelayInSecond);
            } else {
                // If the component does not create its own thread, then we do not create (or start) it
                // because otherwise it would capture the current (MCS) thread.
                this->Logger()->warn("ComponentStart: not starting component (task) {} because it would capture MCS thread", arg.ComponentName);
                return;
            }
        }
        component->Start();
    }
    else {
        this->Logger()->error("{}{}{}", "ComponentStart: could find component \"", arg.ComponentName, "\"");
    }
}

void mtsManagerComponent::ComponentStop(const mtsComponentStatusControl & arg)
{
    // Check if command is for this component (MCS)
    if (arg.ComponentName == this->GetName()) {
        this->Logger()->warn("ComponentStop for {} ignored.", arg.ComponentName);
        return;
    }
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (component) {
        component->Suspend();
    }
    else {
        this->Logger()->error("{}{}{}", "ComponentStop: could not find component \"", arg.ComponentName, "\"");
    }
}

void mtsManagerComponent::ComponentResume(const mtsComponentStatusControl & arg)
{
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (component) {
        // Wait if desired
        osaSleep(arg.DelayInSecond);

        // Resume (Start) the component
        component->Start();
    }
    else {
        this->Logger()->error("{}{}{}", "ComponentResume: did not find component \"", arg.ComponentName, "\"");
    }
}

void mtsManagerComponent::ComponentGetState(const mtsDescriptionComponent &arg,
                                            mtsComponentState &state) const
{
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (component) {
        component->GetState(state);
    }
    else {
        this->Logger()->error("{}{}{}", "ComponentGetState: did not find component \"", arg.ComponentName, "\"");
    }
}

void mtsManagerComponent::LoadLibrary(const mtsDescriptionLoadLibrary &lib, bool &result) const
{
    osaDynamicLoader dl;
    result = dl.Load(pathFromUTF8(lib.LibraryName));
}

void mtsManagerComponent::GetNamesOfComponents(std::vector<std::string> & names) const
{
    ComponentMap.GetNames(names);
}

void mtsManagerComponent::GetDescriptionsOfComponents(std::vector<mtsDescriptionComponent> & descriptions) const
{
    descriptions.clear();
    ComponentMapType::MapType::const_iterator it = ComponentMap.begin();
    const ComponentMapType::MapType::const_iterator itEnd = ComponentMap.end();
    for (; it != itEnd; ++it) {
        mtsDescriptionComponent desc;
        desc.ComponentName = it->first;
        mtsComponent * component = it->second;
        if (component) {
            desc.ClassName = component->Services()->GetName();
            desc.Tags = component->mTags;
        }
        descriptions.push_back(desc);
    }
}

void mtsManagerComponent::GetNamesOfInterfaces(
    const mtsDescriptionComponent & arg, mtsDescriptionInterface & interfaces) const
{
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (component) {
        interfaces.ComponentName = arg.ComponentName;
        // Get a list of required interfaces
        interfaces.InterfaceRequiredNames = component->GetNamesOfInterfacesRequired();
        // Get a list of provided interfaces
        interfaces.InterfaceProvidedNames = component->GetNamesOfInterfacesProvided();
    }
    else {
        this->Logger()->error("{}{}{}", "GetNamesOfInterfaces: did not find component \"", arg.ComponentName, "\"");
    }
}

void mtsManagerComponent::GetDescriptionsOfInterfaces(
    const mtsDescriptionComponent & arg, mtsDescriptionInterfaceFull & interfaces) const
{
    mtsComponent * component = GetComponent(arg.ComponentName);
    if (component) {
        std::vector<std::string>::const_iterator it;
        // Get a list of required interfaces
        std::vector<std::string> interfaceRequiredNames = component->GetNamesOfInterfacesRequired();
        for (it = interfaceRequiredNames.begin(); it != interfaceRequiredNames.end(); ++it) {
            mtsInterfaceRequired * required = component->GetInterfaceRequired(*it);
            if (required) {
                mtsDescriptionInterfaceFullName desc;
                desc.ComponentName = arg.ComponentName;
                desc.InterfaceName = *it;
                desc.Tags = required->GetTags();
                interfaces.Required.push_back(desc);
            }
        }
        // Get a list of provided interfaces
        std::vector<std::string> interfaceProvidedNames = component->GetNamesOfInterfacesProvided();
        for (it = interfaceProvidedNames.begin(); it != interfaceProvidedNames.end(); ++it) {
            mtsInterfaceProvided * provided = component->GetInterfaceProvided(*it);
            if (provided) {
                mtsDescriptionInterfaceFullName desc;
                desc.ComponentName = arg.ComponentName;
                desc.InterfaceName = *it;
                desc.Tags = provided->GetTags();
                interfaces.Provided.push_back(desc);
            }
        }
    }
    else {
        this->Logger()->error("{}{}{}", "GetDescriptionsOfInterfaces: did not find component \"", arg.ComponentName, "\"");
    }
}

void mtsManagerComponent::GetListOfConnections(std::vector<mtsDescriptionConnection> & listOfConnections) const
{
    // Loop through components, looking at required and input interfaces, which can have at most
    // one connection (as opposed to provided or output interfaces, which can have multiple).
    typename ComponentMapType::const_iterator itComp;
    for (itComp = ComponentMap.begin(); itComp != ComponentMap.end(); itComp++) {
        mtsComponent *component = itComp->second;
        // Get a list of required interfaces
        std::vector<std::string> interfaceRequiredNames = component->GetNamesOfInterfacesRequired();
        typename std::vector<std::string>::const_iterator itReq;
        for (itReq = interfaceRequiredNames.begin(); itReq != interfaceRequiredNames.end(); ++itReq) {
            const mtsInterfaceRequired * required = component->GetInterfaceRequired(*itReq);
            CMN_ASSERT(required);
            const mtsInterfaceProvided * provided = required->GetConnectedInterface();
            if (provided) {
                if (provided->GetOriginalInterface()) {
                    provided = provided->GetOriginalInterface();
                }
                listOfConnections.emplace_back(itComp->first, *itReq,
                                               provided->GetComponent()->GetName(), provided->GetName());
            }
        }
    }
    std::sort(listOfConnections.begin(), listOfConnections.end());
}

void mtsManagerComponent::GetListOfComponentClasses(std::vector <mtsDescriptionComponentClass> & listOfComponentClasses) const
{
    // PK TODO: check processName

    // Loop through the class register, looking for components that can be created with one argument
    // or derived from mtsComponent (and have dynamic creation enabled).
    cmnClassRegister::const_iterator it = cmnClassRegister::begin();
    while (it != cmnClassRegister::end()) {
        if (it->second->OneArgConstructorAvailable()) {
            // CMN_DYNAMIC_CREATION_ONEARG or CMN_DYNAMIC_CREATION_SETNAME
            mtsDescriptionComponentClass classInfo;
            classInfo.ClassName = it->first;
            const cmnClassServicesBase *argServices = it->second->GetConstructorArgServices();
            if (argServices) {
                classInfo.ArgType = argServices->GetName();
                classInfo.ArgTypeId = argServices->TypeInfoPointer()->name();
            }
            listOfComponentClasses.push_back(classInfo);
        }
        else if (it->second->HasDynamicCreation() && it->second->IsDerivedFrom<mtsComponent>()) {
            // Backward compatibility (CMN_DYNAMIC_CREATION)
            mtsDescriptionComponentClass classInfo;
            classInfo.ClassName = it->first;
            classInfo.ArgType = "std::string";
            classInfo.ArgTypeId = typeid(std::string).name();
            listOfComponentClasses.push_back(classInfo);
        }
        it++;
    }
}

void mtsManagerComponent::GetInterfaceProvidedDescription(const mtsDescriptionInterface & intfc,
                                                          mtsInterfaceProvidedDescription & description) const
{
    if (intfc.InterfaceProvidedNames.size() < 1) {
        this->Logger()->error("{}{}{}", "GetInterfaceProvidedDescription: provided interface name not specified for component \"", intfc.ComponentName, "\"");
        return;
    }

    // Get component specified
    mtsComponent * component = GetComponent(intfc.ComponentName);
    if (!component) {
        this->Logger()->error("{}{}{}", "GetInterfaceProvidedDescription: did not find component \"", intfc.ComponentName, "\"");
        return;
    }

    // Get provided interface specified
    std::string interfaceName(intfc.InterfaceProvidedNames[0]);
    mtsInterfaceProvided * interfaceProvided = component->GetInterfaceProvided(interfaceName);
    if (!interfaceProvided) {
        this->Logger()->error("{}{}{}{}{}", "GetInterfaceProvidedDescription: no provided interface \"", interfaceName, "\" found in component \"", intfc.ComponentName, "\"");
        return;
    }

    // Extract complete information about all commands and event generators in
    // the provided interface specified. Argument prototypes are serialized.
    description.InterfaceName = interfaceName;
    if (!interfaceProvided->GetDescription(description)) {
        this->Logger()->error("{}{}{}{}{}", "GetInterfaceProvidedDescription: failed to get complete information of \"", interfaceName, "\" found in component \"", intfc.ComponentName, "\"");
        description.InterfaceName.clear();
    }
}

void mtsManagerComponent::GetInterfaceRequiredDescription(const mtsDescriptionInterface & intfc,
                                                          mtsInterfaceRequiredDescription & description) const
{
    if (intfc.InterfaceRequiredNames.size() < 1) {
        this->Logger()->error("{}{}{}", "GetInterfaceRequiredDescription: required interface name not specified for component \"", intfc.ComponentName, "\"");
        return;
    }

    // Get the component instance specified
    mtsComponent * component = GetComponent(intfc.ComponentName);
    if (!component) {
        this->Logger()->error("{}{}{}", "GetInterfaceRequiredDescription: did not find component \"", intfc.ComponentName, "\"");
        return;
    }

    // Get the required interface specified
    std::string interfaceName(intfc.InterfaceRequiredNames[0]);
    mtsInterfaceRequired * requiredInterface = component->GetInterfaceRequired(interfaceName);
    if (!requiredInterface) {
        this->Logger()->error("{}{}{}{}{}", "GetInterfaceRequiredDescription: no required interface \"", interfaceName, "\" found in component \"", intfc.ComponentName, "\"");
        return;
    }

    // Extract complete information about all functions and event handlers in
    // a required interface. Argument prototypes are fetched with serialization.
    description.InterfaceName = interfaceName;
    requiredInterface->GetDescription(description);
}

mtsComponent * mtsManagerComponent::GetComponent(const std::string &componentName) const
{
    return ComponentMap.GetItem(componentName);
}

//********************************** Connect/Disconnect Internal *************************************************

bool mtsManagerComponent::ConnectInternal(const std::string & clientComponentName, const std::string & clientInterfaceName,
                                          const std::string & serverComponentName, const std::string & serverInterfaceName,
                                          const std::string & requestComponentName)
{
    std::vector<std::string> options;
    std::stringstream allOptions;
    std::ostream_iterator<std::string> output(allOptions, ", ");

    mtsComponent * clientComponent = GetComponent(clientComponentName);
    if (!clientComponent) {
        this->Logger()->error("{}{}{}", "ComponentConnect: failed to get client component: \"", clientComponentName, "\"");
        return false;
    }

    mtsComponent * serverComponent = GetComponent(serverComponentName);
    if (!serverComponent) {
        this->Logger()->error("{}{}{}", "ComponentConnect: failed to get server component: \"", serverComponentName, "\"");
        return false;
    }

    // First, try to find the provided interface
    mtsInterfaceProvided * serverInterfaceProvided = serverComponent->GetInterfaceProvided(serverInterfaceName);
    if (!serverInterfaceProvided) {
        // test for swapped interfaces
        this->Logger()->debug("ComponentConnect: looking for provided interface in first component as well");
        serverInterfaceProvided = clientComponent->GetInterfaceProvided(clientInterfaceName);
        if (!serverInterfaceProvided) {
            options = serverComponent->GetNamesOfInterfacesProvided();
            if (options.size() == 0) {
                allOptions << "no provided interface available for this component";
            } else {
                allOptions << "available provided interface(s): ";
                std::copy(options.begin(), options.end(), output);
            }
            return false;
        } else {
            this->Logger()->debug("ComponentConnect: Swapping client/server");
            return ConnectInternal(serverComponentName, serverInterfaceName,
                                   clientComponentName, clientInterfaceName, requestComponentName);
        }
    }

    // Handle connection between required/provided interfaces.
    {
        mtsInterfaceRequired * clientInterfaceRequired = clientComponent->GetInterfaceRequired(clientInterfaceName);
        if (!clientInterfaceRequired) {
            options = clientComponent->GetNamesOfInterfacesRequired();
            if (options.size() == 0) {
                allOptions << "no required interface available for this component";
            } else {
                allOptions << "available required interface(s): ";
                std::copy(options.begin(), options.end(), output);
            }
            return false;
        }

        // Check if the required interface is already connected
        const mtsInterfaceProvided * interfaceConnected = clientInterfaceRequired->GetConnectedInterface();
        if (interfaceConnected) {
            interfaceConnected = interfaceConnected->GetOriginalInterface();
            if (interfaceConnected == serverInterfaceProvided) {
                this->Logger()->error("{}{}{}{}{}", "Connect: failed to connect - already connected interfaces: \"", GetInterfaceUID(clientComponentName, clientInterfaceName), "\" - \"", GetInterfaceUID(serverComponentName, serverInterfaceName), "\"");
            }
            else {
                this->Logger()->error("{}{}{}{}{}{}{}", "Connect: failed to connect: \"", GetInterfaceUID(clientComponentName, clientInterfaceName), "\" - \"", GetInterfaceUID(serverComponentName, serverInterfaceName), " -- required interface already connected to: \"", GetInterfaceUID(interfaceConnected->GetComponentName(), interfaceConnected->GetName()), "\"");
            }
            return false;
        }

        bool success = false;
        // If the server is this component (ManagerComponent), or if the server component is not active, or
        // if the server component is the same as the requestor (and therefore waiting for the connection),
        // we can use the previous implementation (mtsInterfaceRequired::ConnectTo), which directly calls the methods.
        if ((serverComponent == this) ||
            !serverComponent->IsRunning() ||
            (serverComponentName == requestComponentName)) {
            success = clientInterfaceRequired->ConnectTo(serverInterfaceProvided);
        }
        else {
            InterfaceComponentFunctionType * serverFunctionSet = InterfaceComponentFunctionMap.GetItem(serverComponentName);
            if (!serverFunctionSet) {
                this->Logger()->error("ComponentConnect: failed to connect interfaces: {}:{} - {}:{}, failed to get function set for {}", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName, serverComponentName);
                return false;
            }
            if (!serverFunctionSet->GetEndUserInterface.IsValid()) {
                this->Logger()->error("ComponentConnect: GetEndUserInterface invalid for {}", serverComponentName);
                return false;
            }
            if (!serverFunctionSet->AddObserverList.IsValid()) {
                this->Logger()->error("ComponentConnect: AddObserverList invalid for {}", serverComponentName);
                return false;
            }
            mtsEndUserInterfaceArg endUserInterfaceArg(reinterpret_cast<size_t>(serverInterfaceProvided), clientInterfaceName, 0);

#if (CISST_OS == CISST_LINUX_XENOMAI && CISST_MTS_64BIT)
            {
                // See void mtsComponent::InterfaceInternalCommands_GetEndUserInterface()
                // 11/20/13: Patch for cisstDataGenerator
                //endUserInterfaceArg.EndUserInterface = endUserInterfaceArg.OriginalInterface->GetEndUserInterface(clientInterfaceName);
                mtsInterfaceProvided * originalInterface = reinterpret_cast<mtsInterfaceProvided*>(endUserInterfaceArg.OriginalInterface);
                CMN_ASSERT(originalInterface);
                endUserInterfaceArg.EndUserInterface =
                    reinterpret_cast<size_t>(originalInterface->GetEndUserInterface(clientInterfaceName));
            }
#else
            serverFunctionSet->GetEndUserInterface(endUserInterfaceArg, endUserInterfaceArg);
#endif

            mtsInterfaceProvided * endUserInterface = reinterpret_cast<mtsInterfaceProvided*>(endUserInterfaceArg.EndUserInterface);
            if (!endUserInterface) {
                this->Logger()->error("ComponentConnect: failed to get end-user interface for {}", serverComponentName);
                return false;
            }
            success = clientInterfaceRequired->BindCommands(endUserInterface);
            mtsEventHandlerList eventList(endUserInterface);
            clientInterfaceRequired->GetEventList(eventList);

#if (CISST_OS == CISST_LINUX_XENOMAI && CISST_MTS_64BIT)
            {
                // From void mtsInterfaceProvided::AddObserverList(const mtsEventHandlerList & argin, mtsEventHandlerList & argout)
                size_t i;
                for (i = 0; i < eventList.VoidEvents.size(); i++) {
                    eventList.VoidEvents[i].Result = eventList.Provided->AddObserver(eventList.VoidEvents[i].EventName, eventList.VoidEvents[i].HandlerPointer);
                }
                for (i = 0; i < eventList.WriteEvents.size(); i++) {
                    eventList.WriteEvents[i].Result = eventList.Provided->AddObserver(eventList.WriteEvents[i].EventName, eventList.WriteEvents[i].HandlerPointer);
                }
            }
#else
            serverFunctionSet->AddObserverList(eventList, eventList);
#endif
            if (!clientInterfaceRequired->CheckEventList(eventList))
                success = false;
        }
        if (success) {
            this->Logger()->info("ComponentConnect: successfully connected required/provided: {}:{} - {}:{}", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
        } else {
            this->Logger()->error("ComponentConnect: failed to connect required/provided: {}:{} - {}:{}", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
        }
    }

    mtsDescriptionConnection description(clientComponentName, clientInterfaceName,
                                         serverComponentName, serverInterfaceName);
    this->Logger()->info("ComponentConnect: successfully connected: {}", description);
    // Generate the event
    InterfaceComponentEvents_AddConnection(description);
    return true;
}

bool mtsManagerComponent::DisconnectInternal(const std::string & clientComponentName, const std::string & clientInterfaceName,
                                             const std::string & serverComponentName, const std::string & serverInterfaceName,
                                             const std::string & requestComponentName)
{
    mtsComponent * clientComponent = GetComponent(clientComponentName);
    if (!clientComponent) {
        this->Logger()->error("{}{}{}", "ComponentDisconnect: failed to get client component: \"", clientComponentName, "\"");
        return false;
    }

    mtsComponent * serverComponent = GetComponent(serverComponentName);
    if (!serverComponent) {
        this->Logger()->error("{}{}{}", "ComponentDisconnect: failed to get server component: \"", serverComponentName, "\"");
        return false;
    }

    mtsInterfaceProvided * serverInterfaceProvided = serverComponent->GetInterfaceProvided(serverInterfaceName);
    if (!serverInterfaceProvided) {
        // test for swapped interfaces
        this->Logger()->debug("ComponentDisconnect: looking for provided interface in first component as well");
        serverInterfaceProvided = clientComponent->GetInterfaceProvided(clientInterfaceName);
        if (!serverInterfaceProvided) {
            this->Logger()->error("{}{}{}{}{}{}", "ComponentDisconnect: failed to get provided interface \"", serverInterfaceName, "\"", " in component \"", serverComponentName, "\"");
            return false;
        } else {
            this->Logger()->debug("ComponentDisconnect: Swapping client/server");
            return DisconnectInternal(serverComponentName, serverInterfaceName, clientComponentName, clientInterfaceName,
                                      requestComponentName);
        }
    }

    // Handle disconnection between required/provided interfaces.
    {
        mtsInterfaceRequired *clientInterfaceRequired = clientComponent->GetInterfaceRequired(clientInterfaceName);
        if (!clientInterfaceRequired) {
            this->Logger()->error("ComponentDisconnect: failed to disconnect interfaces: {}:{} - {}:{}, client does not have required interface.", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
            return false;
        }
        // Following check should not be necessary -- serverInterfaceProvided should always be the original interface
        // because we obtained it via a string query.
        if (serverInterfaceProvided->GetOriginalInterface()) {
            this->Logger()->error("ComponentDisconnect: failed to disconnect interfaces: {}:{} - {}:{}, did not get original interface.", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
            return false;
        }
        // Different clients can use the same required interface name on this server.
        mtsInterfaceProvided * endUserInterface = clientInterfaceRequired->InterfaceProvided;
        if (!endUserInterface || (endUserInterface != serverInterfaceProvided
                                  && endUserInterface->GetOriginalInterface() != serverInterfaceProvided)) {
            this->Logger()->error("ComponentDisconnect: failed to disconnect interfaces: {}:{} - {}:{}, could not find end-user interface.", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
            return false;
        }
        bool success = false;
        // If the server is this component (ManagerComponent), or if it is not active, or if it is the same as the requestor,
        // we can directly call the methods. Note that we could use the StateChange mutex to make sure that the state
        // does not change during execution of this method, but that is unlikely.
        if ((serverComponent == this) || !serverComponent->IsRunning() || (serverComponentName == requestComponentName)) {
            mtsEventHandlerList eventList(endUserInterface);
            clientInterfaceRequired->GetEventList(eventList);
            // Following could use serverInterfaceProvided or endUserInterface
            endUserInterface->RemoveObserverList(eventList, eventList);
            success = clientInterfaceRequired->CheckEventList(eventList);
            // Now, pause/stop the client component (if not this component).  In the future, the component could be left
            // running if the required interface is MTS_OPTIONAL.
            if (clientComponent != this)
                clientComponent->Suspend();
            clientInterfaceRequired->DetachCommands();
            if (serverInterfaceProvided->RemoveEndUserInterface(endUserInterface, clientInterfaceName) != 0) {
                this->Logger()->warn("ComponentDisconnect: failed to remove end user interface for client {}:{}", clientComponentName, clientInterfaceName);
                success = false;
            }
        }
        else {
            mtsExecutionResult executionResult;
            InterfaceComponentFunctionType * serverFunctionSet = InterfaceComponentFunctionMap.GetItem(serverComponentName);
            if (!serverFunctionSet) {
                this->Logger()->error("ComponentDisconnect: failed to get function set for {}", serverComponentName);
                return false;
            }
            if (!serverFunctionSet->RemoveEndUserInterface.IsValid()) {
                this->Logger()->error("ComponentDisconnect: RemoveEndUserInterface invalid for {}", serverComponentName);
                return false;
            }
            if (!serverFunctionSet->RemoveObserverList.IsValid()) {
                this->Logger()->error("ComponentDisconnect: RemoveObserverList invalid for {}", serverComponentName);
                return false;
            }
            mtsEventHandlerList eventList(endUserInterface);
            clientInterfaceRequired->GetEventList(eventList);
            executionResult = serverFunctionSet->RemoveObserverList(eventList, eventList);
            if (!executionResult.IsOK()) {
                this->Logger()->error("{}{})", "ComponentDisconnect: failed to execute command \"RemoveObserverList\" (error ", executionResult);
            }
            success = clientInterfaceRequired->CheckEventList(eventList);
            mtsEndUserInterfaceArg endUserInterfaceArg(reinterpret_cast<size_t>(serverInterfaceProvided),
                                                       clientInterfaceName,
                                                       reinterpret_cast<size_t>(endUserInterface));
            if (clientComponent == this) {
                // If client component in the Manager Component, server provided interface must be the internal
                // interface. Since we are disconnecting it, we cannot use it, so we instead directly call the
                // provided interface method. To be safe, we could suspend the server component.
                if (serverInterfaceProvided->RemoveEndUserInterface(endUserInterface, clientInterfaceName) != 0) {
                    this->Logger()->warn("ComponentDisconnect: could not remove end user interface from {}", serverComponentName);
                    success = false;
                }
            }
            else {
                // Pause/stop the client component.  In the future, the component could be left
                // running if the required interface is MTS_OPTIONAL.
                clientComponent->Suspend();
                executionResult = serverFunctionSet->RemoveEndUserInterface(endUserInterfaceArg, endUserInterfaceArg);
                if (!executionResult.IsOK()) {
                    this->Logger()->error("{}{})", "ComponentDisconnect: failed to execute command \"RemoveEndUserInterface\" (error ", executionResult);
                    success = false;
                }
                if (endUserInterfaceArg.EndUserInterface != 0) {
                    this->Logger()->warn("ComponentDisconnect: failed to remove end-user interface for {}", serverComponentName);
                    success = false;
                }
            }
        }
        clientInterfaceRequired->DetachCommands();
        if (success) {
            this->Logger()->info("ComponentDisconnect: successfully disconnected required/provided: {}:{} - {}:{}", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
        } else {
            this->Logger()->error("ComponentDisconnect: failed to disconnect required/provided: {}:{} - {}:{}", clientComponentName, clientInterfaceName, serverComponentName, serverInterfaceName);
            return false;
        }
    }

    mtsDescriptionConnection description(
        clientComponentName, clientInterfaceName,
        serverComponentName, serverInterfaceName);

    // Generate the event
    InterfaceComponentEvents_RemoveConnection(description);
    return true;
}


//**************************************************************************************************************************

bool mtsManagerComponent::AddNewClientComponent(const std::string & clientComponentName)
{
    // Create a new set of function objects
    InterfaceComponentFunctionType * newFunctionSet = new InterfaceComponentFunctionType;

    const std::string interfaceName = mtsManagerComponentBase::GetNameOfInterfaceComponentRequiredFor(clientComponentName);
    mtsInterfaceRequired * required = AddInterfaceRequired(interfaceName);
    if (!required) {
        this->Logger()->error("{}{}", "AddNewClientComponent: failed to create \"Component\" required interface: ", interfaceName);
        return false;
    }
    required->AddFunction(mtsManagerComponentBase::CommandNames::GetEndUserInterface,
                          newFunctionSet->GetEndUserInterface);
    required->AddFunction(mtsManagerComponentBase::CommandNames::AddObserverList,
                          newFunctionSet->AddObserverList);
    required->AddFunction(mtsManagerComponentBase::CommandNames::RemoveEndUserInterface,
                          newFunctionSet->RemoveEndUserInterface);
    required->AddFunction(mtsManagerComponentBase::CommandNames::RemoveObserverList,
                          newFunctionSet->RemoveObserverList);
    required->AddEventHandlerWrite(&mtsManagerComponent::HandleChangeStateFromComponent, this,
                                   mtsManagerComponentBase::EventNames::ChangeState);

    // Remember a required interface (InterfaceComponent's required interface)
    // to connect it to the provided interface (InterfaceInternals's provided
    // interface).
    if (!InterfaceComponentFunctionMap.AddItem(clientComponentName, newFunctionSet)) {
        this->Logger()->error("{}{}{}{}{}", "AddNewClientComponent: failed to add \"Component\" required interface: ", "\"", clientComponentName, "\", ", interfaceName);
        return false;
    }

    this->Logger()->info("AddNewClientComponent: successfully added new client component: {}", clientComponentName);

    return true;
}

void mtsManagerComponent::HandleChangeStateFromComponent(const mtsComponentStateChange &stateChange)
{
    this->Logger()->info("MCS got ChangeState event for {}", stateChange.ComponentName);
    InterfaceComponentEvents_ChangeState(stateChange);
}

bool mtsManagerComponent::ConnectToManagerComponent(const std::string & componentName)
{
    mtsComponent * component = GetComponent(componentName);
    if (!component) {
        this->Logger()->error("ConnectToManagerComponent: no component found with name of {}{}{}", "\"", componentName, "\"");
        return false;
    }

    // Connect InterfaceComponent's required interface to InterfaceInternal's
    // provided interface of the connecting component.
    const std::string nameOfInterfaceComponentRequired
        = mtsManagerComponentBase::GetNameOfInterfaceComponentRequiredFor(componentName);
    if (!ConnectInternal(GetName(), nameOfInterfaceComponentRequired,
                         componentName, mtsManagerComponentBase::GetNameOfInterfaceInternalProvided(),
                         GetName())) {
        this->Logger()->error("ConnectToManagerComponent: failed to connect: {}:{} - {}:{}", GetName(), nameOfInterfaceComponentRequired, componentName, mtsManagerComponentBase::GetNameOfInterfaceInternalProvided());
        return false;
    }

    // If a component has support for the dynamic component control services,
    // connect InterfaceInternal's required interface to InterfaceComponent's
    // provided interface (except for LCM, which has already been done).
    if (!mtsManagerComponentBase::IsManagerComponent(componentName) &&
        component->GetInterfaceRequired(mtsManagerComponentBase::GetNameOfInterfaceInternalRequired())) {
        if (!ConnectInternal(component->GetName(), mtsManagerComponentBase::GetNameOfInterfaceInternalRequired(),
                             GetName(), mtsManagerComponentBase::GetNameOfInterfaceComponentProvided(),
                             GetName())) {
            this->Logger()->error("ConnectToManagerComponent: failed to connect: {}:{} - {}:{}", component->GetName(), mtsManagerComponentBase::GetNameOfInterfaceInternalRequired(), GetName(), mtsManagerComponentBase::GetNameOfInterfaceComponentProvided());
            return false;
        }
    }

    return true;
}

bool mtsManagerComponent::DisconnectFromManagerComponent(const std::string & componentName)
{
    mtsComponent * component = ComponentMap.GetItem(componentName);
    if (!component) {
        this->Logger()->warn("DisconnectFromManagerComponent: no component found with name of {}{}{}", "\"", componentName, "\"");
        return false;
    }

    // If the component has support for dynamic component control services,
    // disconnect InterfaceInternal's required interface from InterfaceComponent's
    // provided interface.
    if (component->GetInterfaceRequired(mtsManagerComponentBase::GetNameOfInterfaceInternalRequired())) {
        if (!DisconnectInternal(componentName, mtsManagerComponentBase::GetNameOfInterfaceInternalRequired(),
                                GetName(), mtsManagerComponentBase::GetNameOfInterfaceComponentProvided(),
                                GetName())) {
            this->Logger()->warn("DisconnectFromManagerComponent: failed to disconnect: {}:{} - {}:{}", componentName, mtsManagerComponentBase::GetNameOfInterfaceInternalRequired(), GetName(), mtsManagerComponentBase::GetNameOfInterfaceComponentProvided());
        }
    }
    // Remove internal connection between MCS and component
    const std::string nameOfInterfaceComponentRequired
                      = mtsManagerComponentBase::GetNameOfInterfaceComponentRequiredFor(componentName);
    if (!DisconnectInternal(GetName(), nameOfInterfaceComponentRequired,
                            componentName, mtsManagerComponentBase::GetNameOfInterfaceInternalProvided(),
                            GetName())) {
        this->Logger()->warn("DisconnectFromManagerComponent: failed to disconnect: {}:{} - {}:{}", GetName(), nameOfInterfaceComponentRequired, componentName, mtsManagerComponentBase::GetNameOfInterfaceInternalProvided());
    }
    // Next, remove the internal required interface
    if (!RemoveInterfaceRequired(nameOfInterfaceComponentRequired)) {
        this->Logger()->warn("DisconnectFromManagerComponent: failed to remove required interface {}", nameOfInterfaceComponentRequired);
    }

    // Next, remove the function set
    InterfaceComponentFunctionType * functionSet = InterfaceComponentFunctionMap.GetItem(componentName);
    if (functionSet) {
        InterfaceComponentFunctionMap.RemoveItem(componentName);
    }
    else {
        this->Logger()->warn("{}{}{}", "DisconnectFromManagerComponent: failed to get function set for component \"", componentName, "\"");
    }

    // For now, return true because failure to disconnect an interface is not critical
    return true;
}
