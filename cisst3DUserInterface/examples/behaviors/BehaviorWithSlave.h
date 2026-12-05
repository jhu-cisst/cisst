// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi, Simon DiMaio, Anton Deguet
// Created on: 2008-05-23
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisst3DUserInterface.h>

class BehaviorWithSlave : public ui3BehaviorBase
{
public:
    BehaviorWithSlave(const std::string & name);
    ~BehaviorWithSlave();

    void Startup(void);
    void Cleanup(void);
    void ConfigureMenuBar(void);
    bool RunForeground(void);
    bool RunBackground(void);
    bool RunNoInput(void);
    void Configure(const std::string & configFile);
    bool SaveConfiguration(const std::string & configFile);
    inline ui3VisibleObject * GetVisibleObject(void) {
        return this->VisibleObject;
    }

protected:
    unsigned long Ticker;
    void FirstButtonCallback(void);
    void PrimaryMasterButtonCallback(const prmEventButton & event);
    StateType PreviousState;
    bool PreviousMaM;
    vctDouble3 PreviousCursorPosition;
    vctDouble3 Offset;
    vctFrm3 Position;
    bool Following;

    ui3SlaveArm * Slave1;
    prmPositionCartesianGet Slave1Position;

private:
    ui3VisibleObject * VisibleObject;
};

