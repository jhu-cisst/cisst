// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-03-20
//
// Copyright (c) 2010-2026 Johns Hopkins University

#include <cisstCommon/cmnLoggerQtWidget.h>

#include <spdlog/sinks/base_sink.h>

#include <QAbstractTableModel>
#include <QCheckBox>
#include <QComboBox>
#include <QDateTime>
#include <QFont>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QItemDelegate>
#include <QLabel>
#include <QLineEdit>
#include <QPalette>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollBar>
#include <QSortFilterProxyModel>
#include <QTabWidget>
#include <QTableView>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <chrono>
#include <mutex>
#include <string>
#include <vector>

struct cmnLoggerQtLevelEntry {
    const char * Name;
    spdlog::level::level_enum Level;
};

static const cmnLoggerQtLevelEntry cmnLoggerQtLevelEntries[] = {
    {"off",      spdlog::level::off},
    {"critical", spdlog::level::critical},
    {"error",    spdlog::level::err},
    {"warn",     spdlog::level::warn},
    {"info",     spdlog::level::info},
    {"debug",    spdlog::level::debug},
    {"trace",    spdlog::level::trace},
    {nullptr,    spdlog::level::off}
};

static void populateLevelCombo(QComboBox * combo)
{
    for (const cmnLoggerQtLevelEntry * e = cmnLoggerQtLevelEntries; e->Name; ++e) {
        combo->addItem(e->Name, static_cast<int>(e->Level));
    }
}

static void selectComboByLevel(QComboBox * combo, spdlog::level::level_enum level)
{
    const int idx = combo->findData(static_cast<int>(level));
    combo->setCurrentIndex(idx != -1 ? idx : 0);
}

static QString levelName(spdlog::level::level_enum level)
{
    for (const cmnLoggerQtLevelEntry * e = cmnLoggerQtLevelEntries; e->Name; ++e) {
        if (e->Level == level) {
            return QString::fromLatin1(e->Name);
        }
    }
    return QString::number(static_cast<int>(level));
}

static QColor colorForLevel(int level)
{
    switch (static_cast<spdlog::level::level_enum>(level)) {
        case spdlog::level::critical:
        case spdlog::level::err:
            return QColor(0xFF, 0x77, 0x77); // red
        case spdlog::level::warn:
            return QColor(0xFF, 0xCC, 0x44); // amber
        case spdlog::level::debug:
        case spdlog::level::trace:
            return QColor(0x88, 0xFF, 0x88); // green
        default:
            return QColor();
    }
}

// -----------------------------------------------------------------------
// cmnLoggerQtSinkEmitter
// QObject shim bridging spdlog worker threads to the Qt GUI thread.
// -----------------------------------------------------------------------
class cmnLoggerQtSinkEmitter : public QObject
{
    Q_OBJECT
public:
    explicit cmnLoggerQtSinkEmitter(QObject * parent = nullptr): QObject(parent) {}

    void emitEntry(const QString & timestamp, const QString & body, int level) {
        emit EntryReady(timestamp, body, level);
    }

signals:
    void EntryReady(const QString & timestamp, const QString & body, int level);
};

// -----------------------------------------------------------------------
// cmnLoggerQtSpdlogSink
// Custom spdlog sink delivering structured entries to cmnLoggerQtSinkEmitter.
// -----------------------------------------------------------------------
class cmnLoggerQtSpdlogSink : public spdlog::sinks::base_sink<std::mutex>
{
public:
    explicit cmnLoggerQtSpdlogSink(cmnLoggerQtSinkEmitter * emitter):
        m_emitter(emitter)
    {}

protected:
    void sink_it_(const spdlog::details::log_msg & msg) override {
        if (!m_emitter) {
            return;
        }
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            msg.time.time_since_epoch()).count();
        const QString ts = QDateTime::fromMSecsSinceEpoch(ms).time().toString("HH:mm:ss.zzz ");
        const QString loggerStr = QString::fromUtf8(msg.logger_name.data(), static_cast<int>(msg.logger_name.size()));
        const auto lvlSv = spdlog::level::to_string_view(msg.level);
        const QString lvlStr = QString::fromUtf8(lvlSv.data(), static_cast<int>(lvlSv.size()));
        QString payload = QString::fromUtf8(msg.payload.data(), static_cast<int>(msg.payload.size()));
        if (!payload.endsWith('\n')) {
            payload.append('\n');
        }
        const QString body = QString("[%1] [%2] %3").arg(loggerStr, lvlStr, payload);
        m_emitter->emitEntry(ts, body, static_cast<int>(msg.level));
    }

    void flush_() override {}

private:
    cmnLoggerQtSinkEmitter * m_emitter;
};

// -----------------------------------------------------------------------
// cmnLoggerQtLoggerModel
// QAbstractTableModel with two columns: Logger | Level
// -----------------------------------------------------------------------
class cmnLoggerQtLoggerModel : public QAbstractTableModel
{
    struct Entry {
        std::string Name;
        std::shared_ptr<spdlog::logger> Logger;
    };
    std::vector<Entry> Entries;

public:
    explicit cmnLoggerQtLoggerModel(QObject * parent = nullptr):
        QAbstractTableModel(parent)
    {
        Refresh();
    }

    void Refresh(void) {
        std::vector<Entry> current;
        spdlog::apply_all([&](std::shared_ptr<spdlog::logger> l) {
            if (l) {
                current.push_back({l->name(), l});
            }
        });
        std::sort(current.begin(), current.end(),
                  [](const Entry & a, const Entry & b) { return a.Name < b.Name; });

        bool same = (current.size() == Entries.size());
        if (same) {
            for (size_t i = 0; i < current.size(); ++i) {
                if ((current[i].Name != Entries[i].Name) || (current[i].Logger != Entries[i].Logger)) {
                    same = false;
                    break;
                }
            }
        }
        if (!same) {
            beginResetModel();
            Entries = std::move(current);
            endResetModel();
        }
    }

    int rowCount(const QModelIndex & CMN_UNUSED(parent) = QModelIndex()) const override {
        return static_cast<int>(Entries.size());
    }

    int columnCount(const QModelIndex & CMN_UNUSED(parent) = QModelIndex()) const override {
        return 2;
    }

    QVariant headerData(int section, Qt::Orientation orientation, int role) const override {
        if ((orientation == Qt::Horizontal) && (role == Qt::DisplayRole)) {
            switch (section) {
                case 0: return QString("Logger");
                case 1: return QString("Level");
            }
        }
        return QAbstractTableModel::headerData(section, orientation, role);
    }

    QVariant data(const QModelIndex & index, int role) const override {
        if (!index.isValid() || (index.row() >= static_cast<int>(Entries.size()))) {
            return QVariant();
        }
        const Entry & e = Entries[index.row()];
        const auto lvl = e.Logger ? e.Logger->level() : spdlog::level::off;

        if (role == Qt::DisplayRole) {
            switch (index.column()) {
                case 0: return QString::fromStdString(e.Name);
                case 1: return levelName(lvl);
            }
        }
        if (role == Qt::EditRole) {
            switch (index.column()) {
                case 0: return QString::fromStdString(e.Name);
                case 1: return QVariant(static_cast<int>(lvl));
            }
        }
        if (role == Qt::TextAlignmentRole) {
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        }
        if (role == Qt::ToolTipRole) {
            return (index.column() == 0)
                ? QString("Registered spdlog logger name")
                : QString("Log severity threshold — double-click to change");
        }
        return QVariant();
    }

    Qt::ItemFlags flags(const QModelIndex & index) const override {
        if (!index.isValid()) {
            return Qt::NoItemFlags;
        }
        Qt::ItemFlags f = QAbstractTableModel::flags(index);
        if (index.column() == 1) {
            f |= Qt::ItemIsEditable;
        }
        return f;
    }

    bool setData(const QModelIndex & index, const QVariant & value, int role) override {
        if (!index.isValid() || (index.column() != 1)
            || ((role != Qt::EditRole) && (role != Qt::DisplayRole))) {
            return false;
        }
        Entry & e = Entries[index.row()];
        if (e.Logger) {
            e.Logger->set_level(static_cast<spdlog::level::level_enum>(value.toInt()));
            emit dataChanged(index, index);
            return true;
        }
        return false;
    }

    void NotifyAllDataChanged(void) {
        if (!Entries.empty()) {
            emit dataChanged(this->index(0, 1), this->index(static_cast<int>(Entries.size()) - 1, 1));
        }
    }
};

// -----------------------------------------------------------------------
// cmnLoggerQtLevelDelegate
// -----------------------------------------------------------------------
class cmnLoggerQtLevelDelegate : public QItemDelegate
{
public:
    explicit cmnLoggerQtLevelDelegate(QObject * parent = nullptr): QItemDelegate(parent) {}

    QWidget * createEditor(QWidget * parent,
                           const QStyleOptionViewItem & CMN_UNUSED(option),
                           const QModelIndex & CMN_UNUSED(index)) const override {
        QComboBox * cb = new QComboBox(parent);
        populateLevelCombo(cb);
        return cb;
    }

    void setEditorData(QWidget * editor, const QModelIndex & index) const override {
        QComboBox * cb = static_cast<QComboBox *>(editor);
        selectComboByLevel(cb, static_cast<spdlog::level::level_enum>(
            index.model()->data(index, Qt::EditRole).toInt()));
    }

    void setModelData(QWidget * editor, QAbstractItemModel * model,
                      const QModelIndex & index) const override {
        QComboBox * cb = static_cast<QComboBox *>(editor);
        model->setData(index, cb->itemData(cb->currentIndex()).toInt(), Qt::EditRole);
    }

    void updateEditorGeometry(QWidget * editor, const QStyleOptionViewItem & option,
                              const QModelIndex & CMN_UNUSED(index)) const override {
        editor->setGeometry(option.rect);
    }
};

// -----------------------------------------------------------------------
// cmnLoggerQtWidget
// -----------------------------------------------------------------------
cmnLoggerQtWidget::cmnLoggerQtWidget(QWidget * parent):
    Emitter(nullptr)
{
    // Ensure cmnLog default logger exists so the registry is populated
    cmnLog::Logger();

    this->Widget = new QWidget(parent);
    this->Emitter = new cmnLoggerQtSinkEmitter(this->Widget);
    this->QtSink = std::make_shared<cmnLoggerQtSpdlogSink>(this->Emitter);
    this->QtSink->set_level(spdlog::level::trace);
    cmnLog::AddSink(this->QtSink);

    this->Layout = new QVBoxLayout(this->Widget);
    this->Layout->setContentsMargins(0, 0, 0, 0);
    this->Layout->setSpacing(0);

    QTabWidget * tabs = new QTabWidget(this->Widget);
    this->Layout->addWidget(tabs);

    // ================================================================
    // TAB 1 — "Logs"
    // ================================================================
    {
        QWidget * logsTab = new QWidget();
        QVBoxLayout * logsLayout = new QVBoxLayout(logsTab);
        logsLayout->setContentsMargins(5, 5, 5, 5);
        logsLayout->setSpacing(4);

        QHBoxLayout * toolbarLayout = new QHBoxLayout();
        logsLayout->addLayout(toolbarLayout);

        toolbarLayout->addWidget(new QLabel("Max lines:"));
        this->MaxLinesDisplay = new QComboBox(logsTab);
        this->MaxLinesDisplay->addItem("100",  100);
        this->MaxLinesDisplay->addItem("500",  500);
        this->MaxLinesDisplay->addItem("1000", 1000);
        this->MaxLinesDisplay->addItem("5000", 5000);
        this->MaxLinesDisplay->setCurrentIndex(1);
        toolbarLayout->addWidget(this->MaxLinesDisplay);

        QCheckBox * autoScrollCheck = new QCheckBox("Auto-scroll", logsTab);
        autoScrollCheck->setChecked(true);
        toolbarLayout->addWidget(autoScrollCheck);
        toolbarLayout->addStretch();

        QPushButton * clearBtn = new QPushButton("Clear", logsTab);
        toolbarLayout->addWidget(clearBtn);

        this->LogDisplay = new QPlainTextEdit(logsTab);
        this->LogDisplay->setReadOnly(true);
        this->LogDisplay->setMaximumBlockCount(500);
        this->LogDisplay->setLineWrapMode(QPlainTextEdit::NoWrap);
        QFont mono("Monospace");
        mono.setStyleHint(QFont::Monospace);
        mono.setPointSize(9);
        this->LogDisplay->setFont(mono);
        logsLayout->addWidget(this->LogDisplay);

        tabs->addTab(logsTab, "Logs");

        QObject::connect(clearBtn, &QPushButton::clicked, this->LogDisplay, &QPlainTextEdit::clear);

        QObject::connect(this->MaxLinesDisplay, QOverload<int>::of(&QComboBox::currentIndexChanged),
                         [=](int idx) {
                             if (idx != -1) {
                                 this->LogDisplay->setMaximumBlockCount(
                                     this->MaxLinesDisplay->itemData(idx).toInt());
                             }
                         });

        QObject::connect(this->Emitter, &cmnLoggerQtSinkEmitter::EntryReady,
                         this->Widget,
                         [=](const QString & ts, const QString & body, int level) {
                             this->PendingEntries.append({ts, body, level});
                         },
                         Qt::QueuedConnection);

        QTimer * flushTimer = new QTimer(this->Widget);
        flushTimer->setInterval(50);
        QObject::connect(flushTimer, &QTimer::timeout, [=]() {
            if (this->PendingEntries.isEmpty()) {
                return;
            }
            QList<PendingEntry> batch;
            batch.swap(this->PendingEntries);
            QTextCursor cursor = this->LogDisplay->textCursor();
            cursor.movePosition(QTextCursor::End);
            cursor.beginEditBlock();
            QTextCharFormat fmtGrey;
            fmtGrey.setForeground(QColor(0x80, 0x80, 0x80));
            for (const PendingEntry & entry : batch) {
                cursor.setCharFormat(fmtGrey);
                cursor.insertText(entry.Timestamp);
                QTextCharFormat fmtMsg;
                const QColor col = colorForLevel(entry.Level);
                fmtMsg.setForeground(col.isValid() ? col
                                                   : this->LogDisplay->palette().color(QPalette::Text));
                cursor.setCharFormat(fmtMsg);
                cursor.insertText(entry.Body);
            }
            cursor.endEditBlock();
            if (autoScrollCheck->isChecked()) {
                this->LogDisplay->verticalScrollBar()->setValue(
                    this->LogDisplay->verticalScrollBar()->maximum());
            }
        });
        flushTimer->start();
    }

    // ================================================================
    // TAB 2 — "Settings"
    // ================================================================
    {
        QWidget * settingsTab = new QWidget();
        QVBoxLayout * settingsLayout = new QVBoxLayout(settingsTab);
        settingsLayout->setContentsMargins(5, 5, 5, 5);
        settingsLayout->setSpacing(6);

        QHBoxLayout * globalLayout = new QHBoxLayout();
        settingsLayout->addLayout(globalLayout);
        globalLayout->addWidget(new QLabel("Set all loggers to:"));
        this->DefaultLevelCombo = new QComboBox(settingsTab);
        populateLevelCombo(this->DefaultLevelCombo);
        selectComboByLevel(this->DefaultLevelCombo, cmnLog::GetLevel());
        globalLayout->addWidget(this->DefaultLevelCombo);
        QPushButton * applyAllBtn = new QPushButton("Apply to all", settingsTab);
        globalLayout->addWidget(applyAllBtn);
        globalLayout->addStretch();

        QHBoxLayout * searchLayout = new QHBoxLayout();
        settingsLayout->addLayout(searchLayout);
        searchLayout->addWidget(new QLabel("Search logger:"));
        this->LoggerFilterLineEdit = new QLineEdit(settingsTab);
        this->LoggerFilterLineEdit->setPlaceholderText("Filter loggers by name...");
        this->LoggerFilterLineEdit->setClearButtonEnabled(true);
        searchLayout->addWidget(this->LoggerFilterLineEdit);

        this->View = new QTableView(settingsTab);
        settingsLayout->addWidget(this->View);
        this->Model = new cmnLoggerQtLoggerModel(this->View);
        this->ProxyModel = new QSortFilterProxyModel(this->View);
        this->ProxyModel->setSourceModel(this->Model);
        this->ProxyModel->setFilterKeyColumn(0);
        this->ProxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        this->Delegate = new cmnLoggerQtLevelDelegate(this->View);
        this->View->verticalHeader()->hide();
        this->View->setModel(this->ProxyModel);
        this->View->setItemDelegate(this->Delegate);
        this->View->horizontalHeader()->setStretchLastSection(true);
        this->View->setSelectionBehavior(QAbstractItemView::SelectRows);
        this->View->setSelectionMode(QAbstractItemView::SingleSelection);
        this->View->setSortingEnabled(true);
        this->View->horizontalHeader()->setSortIndicator(0, Qt::AscendingOrder);

        tabs->addTab(settingsTab, "Settings");

        QObject::connect(this->LoggerFilterLineEdit, &QLineEdit::textChanged,
                         this->ProxyModel, &QSortFilterProxyModel::setFilterFixedString);

        QObject::connect(applyAllBtn, &QPushButton::clicked, [=]() {
            const auto lvl = static_cast<spdlog::level::level_enum>(
                this->DefaultLevelCombo->currentData().toInt());
            cmnLog::SetLevel(lvl);
            this->Model->NotifyAllDataChanged();
        });
    }

    this->Timer = new QTimer(this->Widget);
    this->Timer->setInterval(1000);
    QObject::connect(this->Timer, &QTimer::timeout, [=]() { this->Model->Refresh(); });
    this->Timer->start();

    this->View->resizeColumnsToContents();
}


cmnLoggerQtWidget::~cmnLoggerQtWidget()
{
    if (this->QtSink) {
        cmnLog::RemoveSink(this->QtSink);
        this->QtSink.reset();
    }
}

#include "cmnLoggerQtWidget.moc"
