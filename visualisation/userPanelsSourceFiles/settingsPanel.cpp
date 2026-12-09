#include "..\\userPanelsHeaderFiles\\settingsPanel.h"
#include "..\\..\\logic\\geometryModule\\header\\square.h"
#include "..\\..\\logic\\geometryModule\\header\\rectangle.h"
#include "..\\..\\logic\\geometryModule\\header\\circle.h"
#include "..\\..\\logic\\geometryModule\\header\\line.h"
#include "..\\..\\logic\\geometryModule\\header\\domain.h"
#include "..\\..\\logic\\geometryModule\\header\\mesh.h"

#include <iostream>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QCheckBox>
#include <QLabel>
#include <QComboBox>
#include <QDoubleSpinBox>

SettingsPanel::SettingsPanel(QWidget *parent):QWidget(parent){
    setupUI();
}

void SettingsPanel::setupUI(){

    QVBoxLayout *settingsPanelLayout = new QVBoxLayout(this);
    this->setLayout(settingsPanelLayout);

    groupBox = new QGroupBox(this);
    groupBoxLayout = new QGridLayout(groupBox);
    groupBoxLayout->setAlignment(Qt::AlignTop);
    groupBox->setLayout(groupBoxLayout);

    settingsPanelLayout->addWidget(groupBox);

    groupBox->setMinimumWidth(300);
    groupBox->setMinimumHeight(650);

    QLabel *beginSettingsPanelLabel = new QLabel("Панель настроек");
    beginSettingsPanelLabel->setAlignment(Qt::AlignCenter);

    groupBoxLayout->addWidget(beginSettingsPanelLabel);

}

void SettingsPanel::clearGroupBox(){
    QLayoutItem *item;
    while ((item = groupBoxLayout->takeAt(0)) != nullptr) {
        if (QWidget *w = item->widget()) delete w;
        delete item;
    }
    buildButton = nullptr;
}

void SettingsPanel::processingOfChangedSettingsPanel(const QString &text, Primitive *primitive){

    if(text == "Квадрат")
        addSquarePrimitiveSettings(primitive);
    else if(text == "Прямоугольник")
        addRectanglePrimitiveSettings(primitive);
    else if(text == "Круг")
        addCirclePrimitiveSettings(primitive);
    else if(text == "Линия")
        addLinePrimitiveSettings(primitive);
    else if(text == "Полигон")
        addPolygonPrimitiveSettings(primitive);
    else if(text == "Импорт")
        addImportPrimitiveSettings(primitive);
    else if(text == "Область")
        addDomainPrimitiveSettings(primitive);
    else{}
}

void SettingsPanel::changeLabelPrimitiveOnListWidget(const QString &text){
    emit labelOfPrimitiveIsChanged();
}

void SettingsPanel::addSquarePrimitiveSettings(Primitive *primitive){

    clearGroupBox();

    Square *square = dynamic_cast<Square*>(primitive);

    buildButton = new LosmocPushButton("Построить геометрию", groupBox);
    buildButton->setIcon(QPixmap("icons\\geometry\\build.png"));
    groupBoxLayout->addWidget(buildButton, 0, 1);

    QLabel *squareLabel = new QLabel("Квадрат", groupBox);
    squareLabel->setFont(QFont("Segoe UI", 15));

    QLabel *squareNameLabel = new QLabel("Название:", groupBox);
    QLineEdit *squareLabelLineEdit = new QLineEdit(square->getLabel(), groupBox);

    groupBoxLayout->addWidget(squareLabel, 0, 0);
    groupBoxLayout->addWidget(squareNameLabel, 1, 0);
    groupBoxLayout->addWidget(squareLabelLineEdit, 1, 1);

    QLabel *typeObjectLabel = new QLabel("Тип объекта:");
    QComboBox *typeObjectComboBox = new QComboBox(groupBox);
    typeObjectComboBox->addItem("Заполненный");
    typeObjectComboBox->addItem("Только границы");
    typeObjectComboBox->setCurrentText(square->getType());
    QLabel *sideLengthLabel = new QLabel("Длина стороны (м):");
    QDoubleSpinBox *sideLengthLineEdit = new QDoubleSpinBox(groupBox);
    sideLengthLineEdit->setValue(square->getSideLength());
    QLabel *centerOfObjectLabel = new QLabel("Точка для перемещения:");
    QComboBox *centerOfObjectComboBox = new QComboBox(groupBox);
    centerOfObjectComboBox->addItem("В центре");
    centerOfObjectComboBox->addItem("В левом верхнем углу");
    centerOfObjectComboBox->setCurrentText(square->getCenter());
    QLabel *objectPositionXLabel = new QLabel("x (м):");
    QDoubleSpinBox *objectPositionXLineEdit = new QDoubleSpinBox(groupBox);
    objectPositionXLineEdit->setValue(square->getX());
    QLabel *objectPositionYLabel = new QLabel("y (м):");
    QDoubleSpinBox *objectPositionYLineEdit = new QDoubleSpinBox(groupBox);
    objectPositionYLineEdit->setValue(square->getY());
    QLabel *rotationValueLabel = new QLabel("Вращение (градусы):");
    QDoubleSpinBox *rotationValueLineEdit = new QDoubleSpinBox(groupBox);
    rotationValueLineEdit->setRange(-360, 360);
    rotationValueLineEdit->setValue(square->getRotation());

    groupBoxLayout->addWidget(typeObjectLabel, 2, 0);
    groupBoxLayout->addWidget(typeObjectComboBox, 2, 1);
    groupBoxLayout->addWidget(sideLengthLabel, 3, 0);
    groupBoxLayout->addWidget(sideLengthLineEdit, 3, 1);
    groupBoxLayout->addWidget(centerOfObjectLabel,4,0);
    groupBoxLayout->addWidget(centerOfObjectComboBox,4,1);
    groupBoxLayout->addWidget(objectPositionXLabel, 5, 0);
    groupBoxLayout->addWidget(objectPositionXLineEdit, 5, 1);
    groupBoxLayout->addWidget(objectPositionYLabel, 6, 0);
    groupBoxLayout->addWidget(objectPositionYLineEdit, 6, 1);
    groupBoxLayout->addWidget(rotationValueLabel, 7, 0);
    groupBoxLayout->addWidget(rotationValueLineEdit, 7, 1);

    //обработка изменения всех полей
    connect(squareLabelLineEdit, &QLineEdit::textChanged, square, &Square::setLabel);
    connect(squareLabelLineEdit, &QLineEdit::textChanged, this, &SettingsPanel::changeLabelPrimitiveOnListWidget);//для изменения названия и в списке элементов
    connect(typeObjectComboBox, &QComboBox::currentTextChanged, square, &Square::setType);
    connect(sideLengthLineEdit, &QDoubleSpinBox::valueChanged, square, &Square::setSideLength);
    connect(centerOfObjectComboBox, &QComboBox::currentTextChanged, square, &Square::setCenter);
    connect(objectPositionXLineEdit, &QDoubleSpinBox::valueChanged, square, &Square::setX);
    connect(objectPositionYLineEdit, &QDoubleSpinBox::valueChanged, square, &Square::setY);
    connect(rotationValueLineEdit, &QDoubleSpinBox::valueChanged, square, &Square::setRotation);

    //Обработка кнопки Построить геометрию для раздела settings у примитивов
    connect(buildButton, &QPushButton::clicked, this, &SettingsPanel::buildAllRequested);
}

void SettingsPanel::addRectanglePrimitiveSettings(Primitive *primitive){

    clearGroupBox();

    Rectangle *rectangle = dynamic_cast<Rectangle*>(primitive);

    buildButton = new LosmocPushButton("Построить геометрию", groupBox);
    buildButton->setIcon(QPixmap("icons\\geometry\\build.png"));
    groupBoxLayout->addWidget(buildButton, 0, 1);

    QLabel *Label = new QLabel("Прямоугольник", groupBox);
    Label->setFont(QFont("Segoe UI", 15));

    QLabel *NameLabel = new QLabel("Название:", groupBox);
    QLineEdit *labelLineEdit = new QLineEdit(rectangle->getLabel(), groupBox);

    groupBoxLayout->addWidget(Label, 0, 0);
    groupBoxLayout->addWidget(NameLabel, 1, 0);
    groupBoxLayout->addWidget(labelLineEdit, 1, 1);

    QLabel *typeObjectLabel = new QLabel("Тип объекта:");
    QComboBox *typeObjectComboBox = new QComboBox(groupBox);
    typeObjectComboBox->addItem("Заполненный");
    typeObjectComboBox->addItem("Только границы");
    typeObjectComboBox->setCurrentText(rectangle->getType());
    QLabel *widthLabel = new QLabel("Ширина (м):");
    QDoubleSpinBox *widthDoubleSpinBox = new QDoubleSpinBox(groupBox);
    widthDoubleSpinBox->setValue(rectangle->getWidth());
    QLabel *heightLabel = new QLabel("Длина (м):");
    QDoubleSpinBox *heightDoubleSpinBox = new QDoubleSpinBox(groupBox);
    heightDoubleSpinBox->setValue(rectangle->getHeight());
    QLabel *centerOfObjectLabel = new QLabel("Точка для перемещения:");
    QComboBox *centerOfObjectComboBox = new QComboBox(groupBox);
    centerOfObjectComboBox->addItem("В центре");
    centerOfObjectComboBox->addItem("В левом верхнем углу");
    centerOfObjectComboBox->setCurrentText(rectangle->getCenter());
    QLabel *objectPositionXLabel = new QLabel("x (м):");
    QDoubleSpinBox *objectPositionXDoubleSpinBox = new QDoubleSpinBox(groupBox);
    objectPositionXDoubleSpinBox->setValue(rectangle->getX());
    QLabel *objectPositionYLabel = new QLabel("y (м):");
    QDoubleSpinBox *objectPositionYDoubleSpinBox = new QDoubleSpinBox(groupBox);
    objectPositionYDoubleSpinBox->setValue(rectangle->getY());
    QLabel *rotationValueLabel = new QLabel("Вращение (градусы):");
    QDoubleSpinBox *rotationValueDoubleSpinBox = new QDoubleSpinBox(groupBox);
    rotationValueDoubleSpinBox->setValue(rectangle->getRotation());
    rotationValueDoubleSpinBox->setRange(-360, 360);

    groupBoxLayout->addWidget(typeObjectLabel, 2, 0);
    groupBoxLayout->addWidget(typeObjectComboBox, 2, 1);
    groupBoxLayout->addWidget(widthLabel, 3, 0);
    groupBoxLayout->addWidget(widthDoubleSpinBox, 3, 1);
    groupBoxLayout->addWidget(heightLabel, 4, 0);
    groupBoxLayout->addWidget(heightDoubleSpinBox, 4, 1);
    groupBoxLayout->addWidget(centerOfObjectLabel,5,0);
    groupBoxLayout->addWidget(centerOfObjectComboBox,5,1);
    groupBoxLayout->addWidget(objectPositionXLabel, 6, 0);
    groupBoxLayout->addWidget(objectPositionXDoubleSpinBox, 6, 1);
    groupBoxLayout->addWidget(objectPositionYLabel, 7, 0);
    groupBoxLayout->addWidget(objectPositionYDoubleSpinBox, 7, 1);
    groupBoxLayout->addWidget(rotationValueLabel, 8, 0);
    groupBoxLayout->addWidget(rotationValueDoubleSpinBox, 8, 1);

    connect(labelLineEdit, &QLineEdit::textChanged, rectangle, &Rectangle::setLabel);
    connect(labelLineEdit, &QLineEdit::textChanged, this, &SettingsPanel::changeLabelPrimitiveOnListWidget);
    connect(typeObjectComboBox, &QComboBox::currentTextChanged, rectangle, &Rectangle::setType);
    connect(widthDoubleSpinBox, &QDoubleSpinBox::valueChanged, rectangle, &Rectangle::setWidth);
    connect(heightDoubleSpinBox, &QDoubleSpinBox::valueChanged, rectangle, &Rectangle::setHeight);
    connect(centerOfObjectComboBox, &QComboBox::currentTextChanged, rectangle, &Rectangle::setCenter);
    connect(objectPositionXDoubleSpinBox, &QDoubleSpinBox::valueChanged, rectangle, &Rectangle::setX);
    connect(objectPositionYDoubleSpinBox, &QDoubleSpinBox::valueChanged, rectangle, &Rectangle::setY);
    connect(rotationValueDoubleSpinBox, &QDoubleSpinBox::valueChanged, rectangle, &Rectangle::setRotation);
    //connect(buildButton, &QPushButton::);

    //Обработка кнопки Построить геометрию для раздела settings у примитивов
    connect(buildButton, &QPushButton::clicked, this, &SettingsPanel::buildAllRequested);
}

void SettingsPanel::addCirclePrimitiveSettings(Primitive *primitive){

    clearGroupBox();

    Circle *circle = dynamic_cast<Circle*>(primitive);

    buildButton = new LosmocPushButton("Построить геометрию", groupBox);
    buildButton->setIcon(QPixmap("icons\\geometry\\build.png"));
    groupBoxLayout->addWidget(buildButton, 0, 1);

    QLabel *label = new QLabel("Круг", groupBox);
    label->setFont(QFont("Segoe UI", 15));

    QLabel *nameLabel = new QLabel("Название:", groupBox);
    QLineEdit *labelLineEdit = new QLineEdit(circle->getLabel(),groupBox);

    groupBoxLayout->addWidget(label, 0, 0);
    groupBoxLayout->addWidget(nameLabel, 1, 0);
    groupBoxLayout->addWidget(labelLineEdit, 1, 1);

    QLabel *typeObjectLabel = new QLabel("Тип объекта:");
    QComboBox *typeObjectComboBox = new QComboBox(groupBox);
    typeObjectComboBox->addItem("Заполненный");
    typeObjectComboBox->addItem("Только границы");
    typeObjectComboBox->setCurrentText(circle->getType());
    QLabel *radiusLabel = new QLabel("Радиус (м):");
    QDoubleSpinBox *radiusDoubleSpinBox = new QDoubleSpinBox(groupBox);
    radiusDoubleSpinBox->setValue(circle->getRadius());
    QLabel *sectorAngleLabel = new QLabel("Угол сектора (градусы):");
    QDoubleSpinBox *sectorAngleDoubleSpinBox = new QDoubleSpinBox(groupBox);
    sectorAngleDoubleSpinBox->setValue(circle->getSectorAngle());
    sectorAngleDoubleSpinBox->setRange(0, 360);
    QLabel *centerOfObjectLabel = new QLabel("Точка для перемещения:");
    QComboBox *centerOfObjectComboBox = new QComboBox(groupBox);
    centerOfObjectComboBox->addItem("В центре");
    centerOfObjectComboBox->addItem("В левом верхнем углу");
    centerOfObjectComboBox->setCurrentText(circle->getCenter());
    QLabel *objectPositionXLabel = new QLabel("x (м):");
    QDoubleSpinBox *objectPositionXDoubleSpinBox = new QDoubleSpinBox(groupBox);
    objectPositionXDoubleSpinBox->setValue(circle->getX());
    QLabel *objectPositionYLabel = new QLabel("y (м):");
    QDoubleSpinBox *objectPositionYDoubleSpinBox = new QDoubleSpinBox(groupBox);
    objectPositionYDoubleSpinBox->setValue(circle->getY());
    QLabel *rotationValueLabel = new QLabel("Вращение (градусы):");
    QDoubleSpinBox *rotationValueDoubleSpinBox = new QDoubleSpinBox(groupBox);
    rotationValueDoubleSpinBox->setRange(-360, 360);
    rotationValueDoubleSpinBox->setValue(circle->getRotation());

    groupBoxLayout->addWidget(typeObjectLabel, 2, 0);
    groupBoxLayout->addWidget(typeObjectComboBox, 2, 1);
    groupBoxLayout->addWidget(radiusLabel, 3, 0);
    groupBoxLayout->addWidget(radiusDoubleSpinBox, 3, 1);
    groupBoxLayout->addWidget(sectorAngleLabel, 4, 0);
    groupBoxLayout->addWidget(sectorAngleDoubleSpinBox, 4, 1);
    groupBoxLayout->addWidget(centerOfObjectLabel,5,0);
    groupBoxLayout->addWidget(centerOfObjectComboBox,5,1);
    groupBoxLayout->addWidget(objectPositionXLabel, 6, 0);
    groupBoxLayout->addWidget(objectPositionXDoubleSpinBox, 6, 1);
    groupBoxLayout->addWidget(objectPositionYLabel, 7, 0);
    groupBoxLayout->addWidget(objectPositionYDoubleSpinBox, 7, 1);
    groupBoxLayout->addWidget(rotationValueLabel, 8, 0);
    groupBoxLayout->addWidget(rotationValueDoubleSpinBox, 8, 1);

    connect(labelLineEdit, &QLineEdit::textChanged, circle, &Circle::setLabel);
    connect(labelLineEdit, &QLineEdit::textChanged, this, &SettingsPanel::changeLabelPrimitiveOnListWidget);
    connect(typeObjectComboBox, &QComboBox::currentTextChanged, circle, &Circle::setType);
    connect(radiusDoubleSpinBox, &QDoubleSpinBox::valueChanged, circle, &Circle::setRadius);
    connect(sectorAngleDoubleSpinBox, &QDoubleSpinBox::valueChanged, circle, &Circle::setSectorAngle);
    connect(centerOfObjectComboBox, &QComboBox::currentTextChanged, circle, &Circle::setCenter);
    connect(objectPositionXDoubleSpinBox, &QDoubleSpinBox::valueChanged, circle, &Circle::setX);
    connect(objectPositionYDoubleSpinBox, &QDoubleSpinBox::valueChanged, circle, &Circle::setY);
    connect(rotationValueDoubleSpinBox, &QDoubleSpinBox::valueChanged, circle, &Circle::setRotation);

    //Обработка кнопки Построить геометрию для раздела settings у примитивов
    connect(buildButton, &QPushButton::clicked, this, &SettingsPanel::buildAllRequested);
}

void SettingsPanel::addLinePrimitiveSettings(Primitive *primitive){

    clearGroupBox();

    Line *line = dynamic_cast<Line*>(primitive);

    buildButton = new LosmocPushButton("Построить геометрию", groupBox);
    buildButton->setIcon(QPixmap("icons\\geometry\\build.png"));
    groupBoxLayout->addWidget(buildButton, 0, 1);

    QLabel *label = new QLabel("Линия", groupBox);
    label->setFont(QFont("Segoe UI", 15));

    QLabel *nameLabel = new QLabel("Название:", groupBox);
    QLineEdit *labelLineEdit = new QLineEdit(line->getLabel(),groupBox);

    groupBoxLayout->addWidget(label, 0, 0);
    groupBoxLayout->addWidget(nameLabel, 1, 0);
    groupBoxLayout->addWidget(labelLineEdit, 1, 1);


    QLabel *startPointXLabel = new QLabel("Начальная точка X (м):");
    QDoubleSpinBox *startPointXDoubleSpinBox = new QDoubleSpinBox(groupBox);
    startPointXDoubleSpinBox->setValue(line->getStartPointX());
    QLabel *startPointYLabel = new QLabel("Начальная точка Y (м):");
    QDoubleSpinBox *startPointYDoubleSpinBox = new QDoubleSpinBox(groupBox);
    startPointYDoubleSpinBox->setValue(line->getStartPointY());
    QLabel *endPointXLabel = new QLabel("Конечная точка X (м):");
    QDoubleSpinBox *endPointXDoubleSpinBox = new QDoubleSpinBox(groupBox);
    endPointXDoubleSpinBox->setValue(line->getEndPointX());
    QLabel *endPointYLabel = new QLabel("Конечная точка Y (м)");
    QDoubleSpinBox *endPointYDoubleSpinBox = new QDoubleSpinBox(groupBox);
    endPointYDoubleSpinBox->setValue(line->getEndPointY());

    groupBoxLayout->addWidget(startPointXLabel, 2, 0);
    groupBoxLayout->addWidget(startPointXDoubleSpinBox,2,1);
    groupBoxLayout->addWidget(startPointYLabel, 3, 0);
    groupBoxLayout->addWidget(startPointYDoubleSpinBox,3,1);
    groupBoxLayout->addWidget(endPointXLabel,4,0);
    groupBoxLayout->addWidget(endPointXDoubleSpinBox,4,1);
    groupBoxLayout->addWidget(endPointYLabel,5,0);
    groupBoxLayout->addWidget(endPointYDoubleSpinBox,5,1);

    connect(labelLineEdit, &QLineEdit::textChanged, line, &Line::setLabel);
    connect(labelLineEdit, &QLineEdit::textChanged, this, &SettingsPanel::changeLabelPrimitiveOnListWidget);
    connect(startPointXDoubleSpinBox, &QDoubleSpinBox::valueChanged, line, &Line::setStartPointX);
    connect(startPointYDoubleSpinBox, &QDoubleSpinBox::valueChanged, line, &Line::setStartPointY);
    connect(endPointXDoubleSpinBox, &QDoubleSpinBox::valueChanged, line, &Line::setEndPointX);
    connect(endPointYDoubleSpinBox, &QDoubleSpinBox::valueChanged, line, &Line::setEndPointY);

    //Обработка кнопки Построить геометрию для раздела settings у примитивов
    connect(buildButton, &QPushButton::clicked, this, &SettingsPanel::buildAllRequested);
}

void SettingsPanel::addDomainPrimitiveSettings(Primitive *primitive) {
    clearGroupBox();

    Domain *domain = dynamic_cast<Domain*>(primitive);
    if (!domain) return;

    QLabel *label = new QLabel("Расчётная область", groupBox);
    label->setFont(QFont("Segoe UI", 15));
    groupBoxLayout->addWidget(label, 0, 0);

    QLabel *nameLabel = new QLabel("Название:", groupBox);
    QLineEdit *labelLineEdit = new QLineEdit(domain->getLabel(), groupBox);
    groupBoxLayout->addWidget(nameLabel, 1, 0);
    groupBoxLayout->addWidget(labelLineEdit, 1, 1);

    QLabel *infoLabel = new QLabel(
        "Область создана булевой операцией.\n"
        "Редактирование её геометрии пока недоступно.", groupBox);
    infoLabel->setWordWrap(true);
    groupBoxLayout->addWidget(infoLabel, 2, 0, 1, 2);

    connect(labelLineEdit, &QLineEdit::textChanged, domain, &Domain::setLabel);
    connect(labelLineEdit, &QLineEdit::textChanged,
            this, &SettingsPanel::changeLabelPrimitiveOnListWidget);
}

void SettingsPanel::addPolygonPrimitiveSettings(Primitive *primitive){

    clearGroupBox();
}

void SettingsPanel::addImportPrimitiveSettings(Primitive *primitive){

    clearGroupBox();
}

void SettingsPanel::clearSettings(){
    clearGroupBox();

    QLabel *beginSettingsPanelLabel = new QLabel("Панель настроек", groupBox);
    beginSettingsPanelLabel->setAlignment(Qt::AlignCenter);
    groupBoxLayout->addWidget(beginSettingsPanelLabel);

    buildButton = nullptr;
}

void SettingsPanel::showDefaultSettings() {
    currentMesh = nullptr;
    clearGroupBox();

    QLabel *label = new QLabel("Панель настроек", groupBox);
    label->setAlignment(Qt::AlignCenter);
    groupBoxLayout->addWidget(label);
}

void SettingsPanel::showMeshSettings(Mesh *mesh) {
    if (!mesh) return;
    currentMesh = mesh;
    clearGroupBox();

    buildButton = new LosmocPushButton("Построить сетку", groupBox);
    buildButton->setObjectName("buildButton");
    groupBoxLayout->addWidget(buildButton, 0, 1);

    QLabel *title = new QLabel("Сетка (МКР)", groupBox);
    title->setFont(QFont("Segoe UI", 15));
    groupBoxLayout->addWidget(title, 0, 0);

    QLabel *dxLabel = new QLabel("Шаг по X (dx):", groupBox);
    QDoubleSpinBox *dxSpin = new QDoubleSpinBox(groupBox);
    dxSpin->setRange(0.001, 100.0);
    dxSpin->setDecimals(3);
    dxSpin->setValue(mesh->getDx());

    QLabel *dyLabel = new QLabel("Шаг по Y (dy):", groupBox);
    QDoubleSpinBox *dySpin = new QDoubleSpinBox(groupBox);
    dySpin->setRange(0.001, 100.0);
    dySpin->setDecimals(3);
    dySpin->setValue(mesh->getDy());

    groupBoxLayout->addWidget(dxLabel, 1, 0);
    groupBoxLayout->addWidget(dxSpin, 1, 1);
    groupBoxLayout->addWidget(dyLabel, 2, 0);
    groupBoxLayout->addWidget(dySpin, 2, 1);

    QLabel *hint = new QLabel(
        "Сетка построится по всем имеющимся расчётным областям.\n"
        "Узлы внутри вырезанных отверстий будут исключены.",
        groupBox);
    hint->setWordWrap(true);
    groupBoxLayout->addWidget(hint, 3, 0, 1, 2);

    connect(dxSpin, &QDoubleSpinBox::valueChanged, this, [mesh](double val) {
        if (mesh) mesh->setDx(val);
    });
    connect(dySpin, &QDoubleSpinBox::valueChanged, this, [mesh](double val) {
        if (mesh) mesh->setDy(val);
    });
    connect(buildButton, &QPushButton::clicked,
            this, &SettingsPanel::meshBuildRequested);
}

