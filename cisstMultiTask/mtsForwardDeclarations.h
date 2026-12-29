// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2007-10-07
//
// Copyright (c) 2007-2026 Johns Hopkins University

#ifndef _mtsForwardDeclarations_h
#define _mtsForwardDeclarations_h

/*!
  \file
  \brief Forward declarations and \#define for cisstMultiTask
*/

#include <cisstCommon/cmnClassServices.h>
#include <cisstMultiTask/mtsGenericObject.h>

#include <cisstMultiTask/mtsConfig.h>

/*! Queueing policy for the interface */
typedef enum {MTS_COMPONENT_POLICY, MTS_COMMANDS_SHOULD_NOT_BE_QUEUED, MTS_COMMANDS_SHOULD_BE_QUEUED} mtsInterfaceQueueingPolicy;

/*! Queueing policy, i.e. what the user would like to do for
  individual commands added using AddCommandVoid or
  AddCommandWrite as well as event handlers */
typedef enum {MTS_INTERFACE_COMMAND_POLICY, MTS_COMMAND_QUEUED, MTS_COMMAND_NOT_QUEUED} mtsCommandQueueingPolicy;

/*! Queueing policy, i.e. what the user would like to do for
  individual event handlers added using AddEventHandlerVoid or
  AddEventHandlerWrite. */
typedef enum {MTS_INTERFACE_EVENT_POLICY, MTS_EVENT_QUEUED, MTS_EVENT_NOT_QUEUED} mtsEventQueueingPolicy;

/*! Type for optional functions and interfaces */
typedef enum {MTS_OPTIONAL, MTS_REQUIRED} mtsRequiredType;

/*! Type to define is a command is blocking or not */
typedef enum {MTS_BLOCKING, MTS_NOT_BLOCKING} mtsBlockingType;

// commands
class mtsCommandBase;

// void commands
class mtsCommandVoid;
class mtsCommandQueuedVoid;
class mtsFunctionVoid;

// void return commands
class mtsCommandVoidReturn;
template <class _Base> class mtsCommandQueuedVoidReturnBase;
typedef mtsCommandQueuedVoidReturnBase<mtsCommandVoidReturn> mtsCommandQueuedVoidReturn;
class mtsFunctionVoidReturn;

// read commands
class mtsCommandRead;
class mtsFunctionRead;
typedef mtsCommandQueuedVoidReturnBase<mtsCommandRead> mtsCommandQueuedRead;

// write commands
class mtsCommandWriteBase;
template <class _classType, class _argumentType> class mtsCommandWrite;
class mtsFunctionWrite;

// write with returned value commands
class mtsCommandWriteReturn;
template <class _Base> class mtsCommandQueuedWriteReturnBase;
typedef mtsCommandQueuedWriteReturnBase<mtsCommandWriteReturn> mtsCommandQueuedWriteReturn;
class mtsFunctionWriteReturn;

// qualified read commands
class mtsCommandQualifiedRead;
typedef mtsCommandQueuedWriteReturnBase<mtsCommandQualifiedRead> mtsCommandQueuedQualifiedRead;
class mtsFunctionQualifiedRead;

// event receivers
class mtsEventReceiverBase;
class mtsEventReceiverVoid;
class mtsEventReceiverWrite;
class mtsEventHandlerList;

// multicast void command
class mtsMulticastCommandVoid;

// multicast write commands
class mtsMulticastCommandWriteBase;
template <class _argumentType> class mtsMulticastCommandWrite;

// status/warning/error messages
class mtsMessage;

// interfaces and tasks
class mtsInterfaceProvided;
class mtsInterfaceRequired;

class mtsCommandState;
class mtsComponent;
typedef mtsComponent mtsDevice; // for backward compatibility
class mtsTask;
class mtsTaskContinuous;
class mtsTaskPeriodic;
class mtsTaskFromCallback;
class mtsTaskFromSignal;

// containers
class mtsMailBox;
class mtsStateTable;

// data collection class
class mtsCollectorBase;
class mtsCollectorState;

// classes for networked configurations
class mtsProxySerializer;

// managers
class mtsManagerLocal;
#define mtsComponentManager mtsManagerLocal

// dynamic component composition
class mtsManagerComponentServices;
class mtsManagerComponent;

// global function to retrieve object name if available
inline std::string mtsObjectName(const void * CMN_UNUSED(object)) {
    return "UnnamedObject";
}

// overload for mtsGenericObject to give at least the class name
inline std::string mtsObjectName(const mtsGenericObject * object) {
    return object->Services()->GetName();
}

class mtsSerializer;
class mtsDeSerializer;

#endif  // _mtsForwardDeclarations_h
