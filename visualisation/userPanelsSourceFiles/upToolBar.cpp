#include "..\\userPanelsHeaderFiles\\upToolBar.h"

UpToolBar::UpToolBar(QWidget *parent):QToolBar(parent){

    this->setIconSize(QSize(50,30));
    this->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    this->setStyleSheet("QAction { spacing: 0px;}");
    setupUI();
}

void UpToolBar::setupUI(){

    squareToolBarAction = new QAction(QIcon(*squareIcon), tr("Квадрат"));
    rectangleToolBarAction = new QAction(QIcon(*rectangleIcon), tr("Прямоугольник"));
    circleToolBarAction =  new QAction(QIcon(*circleIcon), tr("Круг"));
    lineToolBarAction = new QAction(QIcon(*lineIcon), tr("Линия"));
    polygonToolBarAction = new QAction(QIcon(*polygonIcon), tr("Полигон"));
    importToolBarAction = new QAction(QIcon(*importIcon), tr("Импорт"));
    subtractToolBarAction = new QAction(QIcon(*substractIcon),"Вычитание");

    //прослушиваем нажатия на каждый элемент верхней панели инструментов
    connect(squareToolBarAction, &QAction::triggered, this, &UpToolBar::onSquareToolBarActionClicked);
    connect(rectangleToolBarAction, &QAction::triggered, this, &UpToolBar::onRectangleToolBarActionClicked);
    connect(circleToolBarAction, &QAction::triggered, this, &UpToolBar::onCircleToolBarActionClicked);
    connect(lineToolBarAction, &QAction::triggered, this, &UpToolBar::onLineToolBarActionClicked);
    connect(polygonToolBarAction, &QAction::triggered, this, &UpToolBar::onPolygonToolBarActionClicked);
    connect(importToolBarAction, &QAction::triggered, this, &UpToolBar::onImportToolBarActionClicked);
    connect(subtractToolBarAction, &QAction::triggered, this, [this]() { emit subtractToolBarActionTriggered(); });
}

//Сигналы нажатия для инструментов раздела geometry
void UpToolBar::onSquareToolBarActionClicked(){
    emit squareToolBarActionTriggered(squareToolBarAction->text(), squareToolBarAction->icon());
}
void UpToolBar::onRectangleToolBarActionClicked(){
    emit rectangleToolBarActionTriggered(rectangleToolBarAction->text(), rectangleToolBarAction->icon());
}
void UpToolBar::onCircleToolBarActionClicked(){
    emit circleToolBarActionTriggered(circleToolBarAction->text(), circleToolBarAction->icon());
}
void UpToolBar::onLineToolBarActionClicked(){
    emit lineToolBarActionTriggered(lineToolBarAction->text(), lineToolBarAction->icon());
}
void UpToolBar::onPolygonToolBarActionClicked(){
    emit polygonToolBarActionTriggered(polygonToolBarAction->text(), polygonToolBarAction->icon());
}
void UpToolBar::onImportToolBarActionClicked(){
    emit importToolBarActionTriggered(importToolBarAction->text(), importToolBarAction->icon());
}

void UpToolBar::addGeometryActions(){
    this->clear();

    this->addAction(squareToolBarAction);
    this->addAction(rectangleToolBarAction);
    this->addAction(circleToolBarAction);
    this->addAction(lineToolBarAction);
    this->addAction(polygonToolBarAction);
    this->addAction(importToolBarAction);

    this->addSeparator(); // Визуально отделим фигуры от операций
    this->addAction(subtractToolBarAction); // <--- НОВОЕ
}
void UpToolBar::addMaterialActions(){
    this->clear();
}
void UpToolBar::addPhysicsActions(){
    this->clear();
}
void UpToolBar::addMeshActions(){
    this->clear();
}
void UpToolBar::addStudyActions(){
    this->clear();
}
void UpToolBar::addResultsActions(){
    this->clear();
}