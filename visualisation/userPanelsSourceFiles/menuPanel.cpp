#include "..\\userPanelsHeaderFiles\\menuPanel.h"

#include <QKeySequence>

MenuPanel::MenuPanel(QWidget *parent):QMenuBar(parent){
    setupUI();
}

void MenuPanel::setupUI(){

    fileMenu = this->addMenu("&File");
    quitAction = new QAction(*closeIcon, "Quit", this);
    quitAction->setShortcuts(QKeySequence::Quit);

    newAction = new QAction(*newIcon, "&New", this);
    newAction->setShortcut(QKeySequence(Qt::CTRL + Qt::Key_P));

    openAction = new QAction(*openIcon, "&Open", this);
    openAction->setShortcut(QKeySequence::Open);

    saveAction = new QAction(*saveIcon, "&Save", this);
    saveAction->setShortcut(QKeySequence::Save);

    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addSeparator();
    fileMenu->addAction(quitAction);

    helpMenu = this->addMenu("Help");
    aboutAction = new QAction("About", this);
    aboutAction->setShortcut(QKeySequence(Qt::CTRL+Qt::Key_H));
    helpMenu->addAction(aboutAction);

    connect(quitAction, &QAction::triggered, this, &MenuPanel::onQuitActionClicked);
    connect(saveAction, &QAction::triggered, this, [this]() { emit saveActionTriggered(); });
    connect(openAction, &QAction::triggered, this, [this]() { emit openActionTriggered(); });
    connect(newAction,  &QAction::triggered, this, [this]() { emit newActionTriggered(); });
}

void MenuPanel::onQuitActionClicked(){
    emit quitActionTriggered();
}