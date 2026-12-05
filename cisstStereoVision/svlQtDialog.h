// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs P. Vagvolgyi
// Created on: 2011-06-03
//
// Copyright (c) 2011 Johns Hopkins University

#ifndef _svlQtDialog_h
#define _svlQtDialog_h

#include <cisstOSAbstraction/osaThreadSignal.h>
#include <QtGui>
#include <QDialog>

// Always include last!
#include <cisstStereoVision/svlExportQt.h>

class CISST_EXPORT svlQtDialog : public QDialog
{
    Q_OBJECT

public:
    svlQtDialog(QWidget *parent = 0);

protected:
    void closeEvent(QCloseEvent *event);

public:
    osaThreadSignal EventClosed;
    bool Success;
};

#endif // _svlQtDialog_h

