// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-10-31
//
// Copyright (c) 2013 Johns Hopkins University

#include <cisstMultiTask/mtsComponentState.h>

const mtsComponentState & mtsComponentState::operator = (const Enum & value)
{
    this->SetState(value);
    return *this;
}

bool mtsComponentState::operator == (const mtsComponentState & state) const {
    return (this->State() == state.State());
}

bool mtsComponentState::operator != (const mtsComponentState & state) const {
    return !(*this == state);
}

bool mtsComponentState::operator >= (const mtsComponentState & state) const {
    return (this->State() >= state.State());
}

bool mtsComponentState::operator > (const mtsComponentState & state) const {
    return (this->State() > state.State());
}

bool mtsComponentState::operator <= (const mtsComponentState & state) const {
    return (this->State() <= state.State());
}

bool mtsComponentState::operator < (const mtsComponentState & state) const {
    return (this->State() < state.State());
}
