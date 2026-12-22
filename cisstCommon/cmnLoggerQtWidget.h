// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-03-20
//
// Copyright (c) 2010-2026 Johns Hopkins University

#pragma once

#ifndef _cmnLoggerQtWidget_h
#define _cmnLoggerQtWidget_h

#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnLog.h>

// forward declarations
class QWidget;
class QVBoxLayout;
class QLabel;
class QGridLayout;
class QTableView;
class QLineEdit;
class QComboBox;
class QPlainTextEdit;
class QSortFilterProxyModel;
class QTimer;
#include <QList>
#include <QPair>
#include <QString>

class cmnLoggerQtLoggerModel;
class cmnLoggerQtLevelDelegate;
class cmnLoggerQtSinkEmitter;

// Always include last
#include <cisstCommon/cmnExportQt.h>

/*!
  \brief Qt widget for interactive spdlog level management and live log viewing.

  Provides:
  - "Logs" tab: live log message display with timestamp, logger name, and
    severity-based color coding.
  - "Settings" tab: per-logger spdlog level controls, default level control,
    and a logger name search filter.

  Typical use (via mtsCommandLineOptionsQt -L) or embedded directly:
  \code
    cmnLoggerQtWidget * logger = new cmnLoggerQtWidget(nullptr);
    layout->addWidget(logger->GetWidget());
  \endcode
*/
class CISST_EXPORT cmnLoggerQtWidget: public cmnGenericObject
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION);

public:
    cmnLoggerQtWidget(QWidget * parent = nullptr);
    ~cmnLoggerQtWidget() override;

    /*! Return the top-level QWidget so it can be embedded or shown. */
    inline QWidget * GetWidget(void) { return this->Widget; }

protected:
    struct PendingEntry {
        QString Timestamp;
        QString Body;
        int Level;
    };

    // top-level container
    QWidget     * Widget;
    QVBoxLayout * Layout;

    // Settings tab — default level & logger table
    QComboBox               * DefaultLevelCombo;
    QLineEdit               * LoggerFilterLineEdit;
    cmnLoggerQtLoggerModel  * Model;
    QSortFilterProxyModel   * ProxyModel;
    cmnLoggerQtLevelDelegate * Delegate;
    QTableView              * View;

    // Logs tab
    QPlainTextEdit * LogDisplay;
    QComboBox      * MaxLinesDisplay;

    // spdlog sink capture
    cmnLoggerQtSinkEmitter * Emitter;
    spdlog::sink_ptr         QtSink;
    QList<PendingEntry>      PendingEntries;

    // Periodic logger-list refresh
    QTimer * Timer;
};

CMN_DECLARE_SERVICES_INSTANTIATION(cmnLoggerQtWidget);

#endif // _cmnLoggerQtWidget_h
