// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2019-06-10
//
// Copyright (c) 2019-2020 Johns Hopkins University

#include <cisstParameterTypes/prmOperatingState.h>

bool prmOperatingState::ValidCommand(const prmOperatingState::CommandType & command,
                                     prmOperatingState::StateType & newOperatingState,
                                     std::string & humanReadableMessage)
{
    // find supported transitions
    switch (State()) {
    case DISABLED:
        switch (command) {
        case enable:
            newOperatingState = ENABLED;
            return true;
        case disable:
            newOperatingState = DISABLED;
            return true;
        case unhome:
            newOperatingState = State();
            return true;
        default:
            break;
        }
        break;
    case ENABLED:
        switch (command) {
        case enable:
            newOperatingState = ENABLED;
            return true;
        case disable:
            newOperatingState = DISABLED;
            return true;
        case pause:
            newOperatingState = PAUSED;
            return true;
        case unhome:
            newOperatingState = State();
            return true;
        case home:
            newOperatingState = State();
            return true;
        default:
            break;
        }
        break;
    case PAUSED:
        switch (command) {
        case disable:
            newOperatingState = DISABLED;
            return true;
        case pause:
            newOperatingState = PAUSED;
            return true;
        case resume:
            newOperatingState = ENABLED;
            return true;
        case unhome:
            newOperatingState = State();
            return true;
        default:
            break;
        }
        break;
    case FAULT:
        switch (command) {
        case enable:
            newOperatingState = ENABLED;
            return true;
        case disable:
            newOperatingState = DISABLED;
            return true;
        case unhome:
            newOperatingState = State();
            return true;
        default:
            break;
        }
        break;
    case UNDEFINED:
        break;
    }

    // invalid transitions
    newOperatingState = State();
    humanReadableMessage = "command \"" + CommandTypeToString(command)
        + "\" is not supported in state \"" + StateTypeToString(State())
        + (SubState().empty() ? "\"" : (" (" + SubState() + ")\"")) ;
    return false;
}
