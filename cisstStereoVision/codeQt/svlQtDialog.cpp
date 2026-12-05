// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs P. Vagvolgyi
// Created on: 2011-06-03
//
// Copyright (c) 2011 Johns Hopkins University

#include <cisstStereoVision/svlQtDialog.h>


/*************************/
/*** svlQtDialog class ***/
/*************************/

svlQtDialog::svlQtDialog(QWidget *parent) :
    QDialog(parent)
{
}

void svlQtDialog::closeEvent(QCloseEvent *event)
{
    event->accept();
    Success = true;
    EventClosed.Raise();
}

