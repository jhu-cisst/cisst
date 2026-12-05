// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Praneeth Sadda
// Created on: 2012-05-24
//
// Copyright (c) 2012-2026 Johns Hopkins University

#include <sstream>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QMenu>
#include <QPushButton>

#include <cisstMultiTask/mtsQtCommandSelector.h>
#include <cisstMultiTask/mtsQtScaleAndSignalTool.h>

mtsQtScaleAndSignalTool::mtsQtScaleAndSignalTool(mtsManagerLocal * componentManager, EigenQt::Plot2DWidget * visualizer, QWidget * parent)
    : QWidget(parent), Visualizer(visualizer)
{
    QLayout * layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    QSplitter * splitter = new QSplitter();
    splitter->setOrientation(Qt::Vertical);
    layout->addWidget(splitter);

    splitter->addWidget(new mtsQtScaleEditor(visualizer));
    splitter->addWidget(new mtsQtCommandSelector(componentManager));
}

mtsQtScaleEditor::mtsQtScaleEditor(EigenQt::Plot2DWidget * visualizer, QWidget * parent)
    : QTreeWidget(parent), Visualizer(visualizer), ScaleNameCounter(0)
{
    QStringList headerLabels;
    headerLabels << "Scales";
    setHeaderLabels(headerLabels);
    setSortingEnabled(true);
    BuildTree(visualizer);
    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(ShowContextMenu(const QPoint &)));
}


void mtsQtScaleEditor::BuildTree(EigenQt::Plot2DWidget * visualizer)
{
    const EigenQt::Plot2DWidget::ScalesType & scales = visualizer->scales();
    EigenQt::Plot2DWidget::ScalesType::const_iterator scalesIt = scales.begin();
    const EigenQt::Plot2DWidget::ScalesType::const_iterator scalesEnd = scales.end();
    EigenQt::Plot2DWidget::Scale::SignalsType::const_iterator signalsIt;
    EigenQt::Plot2DWidget::Scale::SignalsType::const_iterator signalsEnd;
    QTreeWidgetItem * scaleItem;
    QStringList strings;

    for (; scalesIt != scalesEnd; ++scalesIt) {
        strings << scalesIt->second->name().c_str();
        scaleItem = new QTreeWidgetItem(strings);
        scaleItem->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled);
        strings.clear();
        addTopLevelItem(scaleItem);
        signalsIt = scalesIt->second->signalMap().begin();
        signalsEnd = scalesIt->second->signalMap().end();
        for (; signalsIt != signalsEnd; ++signalsIt) {
            strings << signalsIt->second->name().c_str();
            scaleItem->addChild(new QTreeWidgetItem(strings));
            strings.clear();
        }
    }
}


void mtsQtScaleEditor::NewScale(void)
{
    std::stringstream ss;
    ss << "Scale " << ++ScaleNameCounter;
    while(Visualizer->findScale(ss.str()) != 0) {
        ss.clear();
        ss << "Scale " << ++ScaleNameCounter;
    }
    Visualizer->addScale(ss.str());
    QStringList strings;
    strings << ss.str().c_str();
    QTreeWidgetItem * scaleItem = new QTreeWidgetItem(strings);
    scaleItem->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled);
    addTopLevelItem(scaleItem);
}


void mtsQtScaleEditor::RenameScale(void)
{
    QTreeWidgetItem * scaleItem = this->findItems(CurrentScale.toLocal8Bit().data(), Qt::MatchCaseSensitive | Qt::MatchFixedString).first();
    this->edit(this->model()->index(this->indexOfTopLevelItem(scaleItem), 0));
}


void mtsQtScaleEditor::DeleteScale(void)
{
    Visualizer->removeScale(CurrentScale.toLocal8Bit().data());
    QTreeWidgetItem * scaleItem = this->findItems(CurrentScale.toLocal8Bit().data(), Qt::MatchCaseSensitive | Qt::MatchFixedString).first();
    this->takeTopLevelItem(this->indexOfTopLevelItem(scaleItem));
}


void mtsQtScaleEditor::ShowContextMenu(const QPoint & point)
{
    QMenu menu(this);
    menu.addAction("&New scale", this, SLOT(NewScale()));
    QTreeWidgetItem * item = this->itemAt(point);
    if(item) {
        menu.addSeparator();
        menu.addAction("&Rename scale", this, SLOT(RenameScale()));
        menu.addAction("&Delete scale", this, SLOT(DeleteScale()));
        menu.addSeparator();
        menu.addAction("&Add signal");
        CurrentScale = item->text(0);
    }
    menu.exec(this->mapToGlobal(point));
}
