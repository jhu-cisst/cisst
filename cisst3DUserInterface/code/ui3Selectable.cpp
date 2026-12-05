// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi, Simon DiMaio, Anton Deguet
// Created on: 2008-06-10
//
// Copyright (c) 2008 Johns Hopkins University

#include <cisst3DUserInterface/ui3Selectable.h>
#include <cisst3DUserInterface/ui3VisibleList.h>

#include <cisstOSAbstraction/osaSleep.h>

ui3Selectable::ui3Selectable(const std::string & name):
    BaseType(name),
    SelectedMember(false),
    MasterArm(0),
    ActivatedMember(false)
{
}


void ui3Selectable::ResetOverallIntention(void)
{
    this->OverallIntention = 0.0;
}


double ui3Selectable::UpdateOverallIntention(double intention)
{
    if (intention > this->OverallIntention) {
        this->OverallIntention = intention;
    }
    return this->OverallIntention;
}


void ui3Selectable::SetActivated(bool activated)
{
    this->ActivatedMember = activated;
    if (activated) {
        this->Show();
    } else {
        this->Hide();
    }
}
