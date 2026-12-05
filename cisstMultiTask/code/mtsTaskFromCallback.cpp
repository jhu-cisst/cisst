// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2008-09-18
//
// Copyright (c) 2008-2010 Johns Hopkins University

#include <cisstMultiTask/mtsTaskFromCallback.h>

#include <thread>

#include <cisstCommon/cmnPortability.h>


/********************* Methods that call user methods *****************/

// We assume that RunInternal can be called multiple times (re-entrant);
// this is possible for callbacks. Thus, we use the inRunInternal flag
// to make sure that re-entrancy is handled.

void * mtsTaskFromCallback::RunInternal(void * CMN_UNUSED(data)) {
    if (inRunInternal) {
        if (this->State == mtsComponentState::ACTIVE) {
           this->OverranPeriod = true;
        }
        return 0;
    }
    inRunInternal = true;
    if (this->State == mtsComponentState::INITIALIZING) {
        this->StartupInternal();
    }
    if (this->State == mtsComponentState::ACTIVE) {
        DoRunInternal();
    }
    if (this->State == mtsComponentState::FINISHING) {
        CMN_LOG_CLASS_INIT_VERBOSE << "RunInternal: end of task " << this->GetName() << std::endl;
        this->CleanupInternal();
    }
    // Make copy on stack before clearing inRunInternal
    void * ret = this->ReturnValue;
    inRunInternal = false;
    return ret;
}


void mtsTaskFromCallback::StartupInternal(void)
{
    if (!Thread.joinable()) {
        CMN_LOG_CLASS_INIT_VERBOSE << "StartupInternal: initializing thread for callback task " << this->GetName() << std::endl;
        ThreadId = std::this_thread::get_id();
    }
    BaseType::StartupInternal();
}


/********************* Methods to change task state ******************/

void mtsTaskFromCallback::Create(void * CMN_UNUSED(data))
{
    if (this->State != mtsComponentState::CONSTRUCTED) {
        CMN_LOG_CLASS_INIT_ERROR << "Create: task " << this->GetName() << " cannot be created, state = "
                                 << this->State << std::endl;
        return;
    }
    ChangeState(mtsComponentState::INITIALIZING);
    if (CheckForOwnThread())
        RunInternal(0);
}


void mtsTaskFromCallback::Start(void)
{
    if (this->State == mtsComponentState::INITIALIZING) {
        if (CheckForOwnThread())
            RunInternal(0);
        WaitToStart(this->InitializationDelay);
    }

    if (this->State == mtsComponentState::READY) {
        CMN_LOG_CLASS_INIT_VERBOSE << "Start: starting task " << this->GetName() << std::endl;
        ChangeState(mtsComponentState::ACTIVE);
        if (CheckForOwnThread())
            RunInternal(0);
    } else if (this->State == mtsComponentState::ACTIVE) {
        // NOP if task is already running
        return;
    } else {
        CMN_LOG_CLASS_INIT_ERROR << "Start: could not start task " << this->GetName() << ", state = " << this->State << std::endl;
    }
}

void mtsTaskFromCallback::Suspend(void)
{
    if (this->State == mtsComponentState::ACTIVE) {
        CMN_LOG_CLASS_RUN_VERBOSE << "Suspend: suspending task " << this->GetName() << std::endl;
        ChangeState(mtsComponentState::READY);
        CMN_LOG_CLASS_RUN_VERBOSE << "Suspend: suspended task " << this->GetName() << std::endl;
    }
}

void mtsTaskFromCallback::Kill(void)
{
    BaseType::Kill();
    if ((this->State == mtsComponentState::FINISHING)&& CheckForOwnThread())
        RunInternal(0);
}
