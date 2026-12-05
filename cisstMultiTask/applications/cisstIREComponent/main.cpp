// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2011-01-04
//
// Copyright (c) 2011-2026 Johns Hopkins University

#include <cisstCommon/cmnObjectRegister.h>
#include <cisstOSAbstraction/osaSleep.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstInteractive/ireTask.h>

// Syntax:
//   cisstIREComponent         -- starts IRE using wxPython
//   cisstIREComponent ipython -- starts IRE using IPython

int main(int argc, char * argv[])
{
#if 0
    // Enable system-wide thread-safe Logger
    mtsManagerLocal::SetLogForwarding(true);
#endif

    // Get the componentManager instance and set operation mode
    mtsManagerLocal * componentManager = mtsManagerLocal::GetInstance();

    cmnObjectRegister::Register("TaskManager", componentManager);

    IRE_Shell shell = IRE_WXPYTHON;
    if ((argc > 1) && (strncmp(argv[1], "ipy", 3) == 0)) {
        shell = IRE_IPYTHON;
    }
    ireTask *ire = new ireTask("IRE", shell);  // Could add startup string as third parameter
    componentManager->AddComponent(ire);

    componentManager->CreateAll();
    componentManager->StartAll();

    // Loop until IRE is exited
    while (!ire->IsTerminated())
        osaSleep(0.5 * cmn_s);  // Wait 0.5 seconds

    componentManager->Cleanup();
    return 0;
}
