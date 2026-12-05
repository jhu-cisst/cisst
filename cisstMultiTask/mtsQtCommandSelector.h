// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda
// Created on: 2012-05-14
//
// Copyright (c) 2012-2026 Johns Hopkins University

#ifndef _mtsQtCommandSelector_h
#define _mtsQtCommandSelector_h

#include <QTreeWidget>

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>

// Always include last
#include <cisstMultiTask/mtsExportQt.h>

class mtsQtCommandSelector : public QTreeWidget {
    Q_OBJECT;  

public:
    mtsQtCommandSelector(mtsManagerLocal* componentManager, QWidget* parent = 0);

private slots:
    void CurrentItemChanged(QTreeWidgetItem* current, QTreeWidgetItem* previous);
    void ItemActivated(QTreeWidgetItem* item, int column);

public slots:
    void Refresh(void);

signals:
    void CommandSelected(QString command);

private:
    void BuildTree(mtsManagerLocal* componentManager);

    mtsManagerLocal* LocalManager;
};

#endif
