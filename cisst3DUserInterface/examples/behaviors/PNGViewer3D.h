// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-04-25
//
// Copyright (c) 2011 Johns Hopkins University

#include <cisst3DUserInterface/ui3BehaviorBase.h>
#include <cisst3DUserInterface/ui3VisibleObject.h>
#include <cisst3DUserInterface/ui3VisibleList.h>
#include <cisst3DUserInterface/ui3Widget3D.h>

// forward declaration for our visible objects
class PNGViewer3DVisibleObject;

// Always include last!
#include <ui3BehaviorsExport.h>


class CISST_EXPORT PNGViewer3D: public ui3BehaviorBase
{
public:
    PNGViewer3D(const std::string & name, const std::string & fileName);
    ~PNGViewer3D();

    void Startup(void) {}
    void Cleanup(void) {}
    void ConfigureMenuBar(void);
    bool RunForeground(void);
    bool RunBackground(void);
    bool RunNoInput(void);
    void OnQuit(void);
    void OnStart(void);
    void Configure(const std::string & CMN_UNUSED(configFile)) {}
    bool SaveConfiguration(const std::string & CMN_UNUSED(configFile)) { return true; }
    ui3VisibleObject * GetVisibleObject(void);

 private:
    ui3Widget3D * Widget3D;
    PNGViewer3DVisibleObject * VisibleObject;
    bool Widget3DHandlesActive;
    void ToggleHandles(void);
    bool PreviousMaM;
    StateType PreviousState;
    vctDouble3 Position;
};
