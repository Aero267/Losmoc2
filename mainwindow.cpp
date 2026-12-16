#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logic/meshModule/meshGenerator.h"
#include "logic/geometryModule/header/square.h"
#include "logic/geometryModule/header/rectangle.h"
#include "logic/geometryModule/header/circle.h"
#include "logic/geometryModule/header/line.h"
#include "logic/geometryModule/header/polygon.h"
#include "logic/geometryModule/header/domain.h"

#include <QSplitter>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QPainterPath>
#include <QPointF>
#include <QList>
#include <cmath>

namespace {

QJsonObject serializePrimitive(Primitive *p) {
    QJsonObject obj;
    if (!p) return obj;

    QString typeStr;
    switch (p->primitiveType()) {
        case PrimitiveType::Square:    typeStr = "Square"; break;
        case PrimitiveType::Rectangle: typeStr = "Rectangle"; break;
        case PrimitiveType::Circle:    typeStr = "Circle"; break;
        case PrimitiveType::Line:      typeStr = "Line"; break;
        case PrimitiveType::Polygon:   typeStr = "Polygon"; break;
        case PrimitiveType::Domain:    typeStr = "Domain"; break;
    }
    obj["type"] = typeStr;
    obj["label"] = p->getLabel();

    if (auto *sq = dynamic_cast<Square*>(p)) {
        QJsonObject params;
        params["fillType"] = sq->getType();
        params["sideLength"] = sq->getSideLength();
        params["center"] = sq->getCenter();
        params["x"] = sq->getX();
        params["y"] = sq->getY();
        params["rotation"] = sq->getRotation();
        obj["params"] = params;
    } else if (auto *r = dynamic_cast<Rectangle*>(p)) {
        QJsonObject params;
        params["fillType"] = r->getType();
        params["width"] = r->getWidth();
        params["height"] = r->getHeight();
        params["center"] = r->getCenter();
        params["x"] = r->getX();
        params["y"] = r->getY();
        params["rotation"] = r->getRotation();
        obj["params"] = params;
    } else if (auto *c = dynamic_cast<Circle*>(p)) {
        QJsonObject params;
        params["fillType"] = c->getType();
        params["radius"] = c->getRadius();
        params["sectorAngle"] = c->getSectorAngle();
        params["center"] = c->getCenter();
        params["x"] = c->getX();
        params["y"] = c->getY();
        params["rotation"] = c->getRotation();
        obj["params"] = params;
    } else if (auto *ln = dynamic_cast<Line*>(p)) {
        QJsonObject params;
        params["startPointSpecify"] = ln->getStartPointSpecify();
        params["startPointX"] = ln->getStartPointX();
        params["startPointY"] = ln->getStartPointY();
        params["endPointSpecify"] = ln->getEndPointSpecify();
        params["endPointX"] = ln->getEndPointX();
        params["endPointY"] = ln->getEndPointY();
        obj["params"] = params;
    } else if (auto *poly = dynamic_cast<Polygon*>(p)) {
        QJsonArray arr;
        for (const QPointF &pt : poly->getVertices()) {
            QJsonObject po;
            po["x"] = pt.x();
            po["y"] = pt.y();
            arr.append(po);
        }
        QJsonObject params;
        params["vertices"] = arr;
        obj["params"] = params;
    } else if (auto *dom = dynamic_cast<Domain*>(p)) {
        obj["base"] = serializePrimitive(dom->getBasePrimitive());
        QJsonArray subs;
        for (Primitive *s : dom->getSubtractedPrimitives()) {
            subs.append(serializePrimitive(s));
        }
        obj["subtractions"] = subs;
    }

    return obj;
}

Primitive* deserializePrimitive(const QJsonObject &obj) {
    const QString typeStr = obj["type"].toString();
    const QString label = obj["label"].toString();

    if (typeStr == "Square") {
        auto *sq = new Square(label);
        QJsonObject p = obj["params"].toObject();
        sq->setType(p["fillType"].toString());
        sq->setSideLength(p["sideLength"].toDouble());
        sq->setCenter(p["center"].toString());
        sq->setX(p["x"].toDouble());
        sq->setY(p["y"].toDouble());
        sq->setRotation(p["rotation"].toDouble());
        return sq;
    } else if (typeStr == "Rectangle") {
        auto *r = new Rectangle(label);
        QJsonObject p = obj["params"].toObject();
        r->setType(p["fillType"].toString());
        r->setWidth(p["width"].toDouble());
        r->setHeight(p["height"].toDouble());
        r->setCenter(p["center"].toString());
        r->setX(p["x"].toDouble());
        r->setY(p["y"].toDouble());
        r->setRotation(p["rotation"].toDouble());
        return r;
    } else if (typeStr == "Circle") {
        auto *c = new Circle(label);
        QJsonObject p = obj["params"].toObject();
        c->setType(p["fillType"].toString());
        c->setRadius(p["radius"].toDouble());
        c->setSectorAngle(p["sectorAngle"].toDouble());
        c->setCenter(p["center"].toString());
        c->setX(p["x"].toDouble());
        c->setY(p["y"].toDouble());
        c->setRotation(p["rotation"].toDouble());
        return c;
    } else if (typeStr == "Line") {
        auto *ln = new Line(label);
        QJsonObject p = obj["params"].toObject();
        ln->setStartPointSpecify(p["startPointSpecify"].toString());
        ln->setStartPointX(p["startPointX"].toDouble());
        ln->setStartPointY(p["startPointY"].toDouble());
        ln->setEndPointSpecify(p["endPointSpecify"].toString());
        ln->setEndPointX(p["endPointX"].toDouble());
        ln->setEndPointY(p["endPointY"].toDouble());
        return ln;
    } else if (typeStr == "Polygon") {
        auto *poly = new Polygon(label);
        QJsonObject p = obj["params"].toObject();
        QJsonArray arr = p["vertices"].toArray();
        QList<QPointF> verts;
        for (const QJsonValue &v : arr) {
            QJsonObject po = v.toObject();
            verts.append(QPointF(po["x"].toDouble(), po["y"].toDouble()));
        }
        poly->setVertices(verts);
        return poly;
    } else if (typeStr == "Domain") {
        Primitive *base = deserializePrimitive(obj["base"].toObject());
        QList<Primitive*> subs;
        QJsonArray arr = obj["subtractions"].toArray();
        for (const QJsonValue &v : arr) {
            Primitive *s = deserializePrimitive(v.toObject());
            if (s) subs.append(s);
        }
        Domain *dom = new Domain(label, QPainterPath());
        dom->setSourcePrimitives(base, subs);
        dom->rebuildPath();
        return dom;
    }

    return nullptr;
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Аэродинамика");
    setWindowIcon(QPixmap("icons\\Losmoc.png"));
    setMinimumHeight(600);
    setMinimumWidth(900);

    globalMesh = new Mesh();

    createMenu();
    createToolBars();
    createCentralWidget();
}

void MainWindow::createMenu()
{
    menu = new MenuPanel(this);
    setMenuBar(menu);
    connect(menu, &MenuPanel::quitActionTriggered, this, &QApplication::quit);
    connect(menu, &MenuPanel::saveActionTriggered, this, &MainWindow::onSaveProject);
    connect(menu, &MenuPanel::openActionTriggered, this, &MainWindow::onOpenProject);
    connect(menu, &MenuPanel::newActionTriggered,  this, &MainWindow::onNewProject);
}

void MainWindow::createToolBars()
{
    leftToolBar = new LeftToolBar(this);
    addToolBar(Qt::LeftToolBarArea, leftToolBar);
    upToolBar = new UpToolBar(this);
    addToolBar(upToolBar);

    connect(leftToolBar, &LeftToolBar::geometryToolBarActionTriggered, upToolBar, &UpToolBar::addGeometryActions);
    connect(leftToolBar, &LeftToolBar::materialToolBarActionTriggered, upToolBar, &UpToolBar::addMaterialActions);
    connect(leftToolBar, &LeftToolBar::physicsToolBarActionTriggered, upToolBar, &UpToolBar::addPhysicsActions);
    connect(leftToolBar, &LeftToolBar::meshToolBarActionTriggered, upToolBar, &UpToolBar::addMeshActions);
    connect(leftToolBar, &LeftToolBar::studyToolBarActionTriggered, upToolBar, &UpToolBar::addStudyActions);
    connect(leftToolBar, &LeftToolBar::resultsToolBarActionTriggered, upToolBar, &UpToolBar::addResultsActions);
}

void MainWindow::createCentralWidget()
{
    mainContainer = new QWidget(this);

    leftWindow = new QWidget(mainContainer);
    centralWindow = new QWidget(mainContainer);
    rightWindow = new QWidget(mainContainer);

    QSplitter *splitter = new QSplitter(Qt::Horizontal, mainContainer);
    splitter->addWidget(leftWindow);
    splitter->addWidget(centralWindow);
    splitter->addWidget(rightWindow);

    splitter->setSizes({ 250, 350, 800 });
    splitter->setChildrenCollapsible(false);

    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 0);
    splitter->setStretchFactor(2, 1);

    QVBoxLayout *mainLayout = new QVBoxLayout(mainContainer);
    mainLayout->addWidget(splitter);

    setCentralWidget(mainContainer);

    createLeftPanel();
    createCentralPanel();
    createRightPanel();
    setupConnections();
}

void MainWindow::createLeftPanel()
{
    QVBoxLayout *layout = new QVBoxLayout(leftWindow);
    layout->setAlignment(Qt::AlignTop);

    QLabel *itemsLabel = new QLabel("Элементы", leftWindow);
    itemsLabel->setAlignment(Qt::AlignHCenter);
    itemsLabel->setFont(QFont("Times New Roman", 18));

    itemsPanel = new ItemsPanel(leftWindow);

    layout->addWidget(itemsLabel);
    layout->addWidget(itemsPanel);
}

void MainWindow::createCentralPanel()
{
    QVBoxLayout *layout = new QVBoxLayout(centralWindow);
    layout->setAlignment(Qt::AlignTop);

    QLabel *settingsLabel = new QLabel("Настройки", centralWindow);
    settingsLabel->setAlignment(Qt::AlignHCenter);
    settingsLabel->setFont(QFont("Times New Roman", 18));

    settings = new SettingsPanel(centralWindow);

    layout->addWidget(settingsLabel);
    layout->addWidget(settings);
}

void MainWindow::createRightPanel()
{
    QVBoxLayout *layout = new QVBoxLayout(rightWindow);
    layout->setAlignment(Qt::AlignTop);

    QLabel *graphicsLabel = new QLabel("Графическое окно", rightWindow);
    graphicsLabel->setAlignment(Qt::AlignHCenter);
    graphicsLabel->setFont(QFont("Times New Roman", 18));

    graphicPanel = new GraphicPanel(rightWindow);
    LogPanel *logPanel = new LogPanel(rightWindow);

    layout->addWidget(graphicsLabel);
    layout->addWidget(graphicPanel);
    layout->addWidget(logPanel);
}

void MainWindow::setupConnections()
{
    connect(upToolBar, &UpToolBar::squareToolBarActionTriggered,    itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::rectangleToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::circleToolBarActionTriggered,    itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::lineToolBarActionTriggered,      itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::polygonToolBarActionTriggered,   itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::importToolBarActionTriggered,    itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::subtractToolBarActionTriggered,  itemsPanel, &ItemsPanel::performSubtractOperation);

    connect(itemsPanel, &ItemsPanel::primitiveIsChecked,   settings, &SettingsPanel::processingOfChangedSettingsPanel);
    connect(settings,   &SettingsPanel::labelOfPrimitiveIsChanged, itemsPanel, &ItemsPanel::updateListWidget);
    connect(itemsPanel, &ItemsPanel::noPrimitiveSelected,  settings, &SettingsPanel::clearSettings);

    connect(itemsPanel, &ItemsPanel::primitivesChanged, this, [this]() {
        graphicPanel->buildAll(itemsPanel->getAllPrimitives());
    });

    connect(settings, &SettingsPanel::buildAllRequested, this, [this]() {
        graphicPanel->buildAll(itemsPanel->getAllPrimitives());
    });

    connect(graphicPanel, &GraphicPanel::graphicsSelectionChanged, itemsPanel, &ItemsPanel::selectPrimitives);
    connect(itemsPanel,  &ItemsPanel::listSelectionChanged,        graphicPanel, &GraphicPanel::selectPrimitives);

    connect(leftToolBar, &LeftToolBar::geometryToolBarActionTriggered, this, [this]() {
        currentSection = "Geometry";
        itemsPanel->setActiveSection("Geometry");
        settings->showDefaultSettings();
        graphicPanel->showMesh(nullptr);
    });

    connect(leftToolBar, &LeftToolBar::meshToolBarActionTriggered, this, [this]() {
        currentSection = "Mesh";
        itemsPanel->setActiveSection("Mesh");
        settings->showMeshSettings(globalMesh);
        if (globalMesh && !globalMesh->isEmpty()) {
            graphicPanel->showMesh(globalMesh);
        }
    });

    connect(settings, &SettingsPanel::meshBuildRequested, this, &MainWindow::onBuildMesh);
    connect(settings, &SettingsPanel::exportMeshRequested, this, &MainWindow::onExportMesh);

    connect(settings, &SettingsPanel::geometryChanged, this, [this]() {
        graphicPanel->buildAll(itemsPanel->getAllPrimitives());
    });
}

void MainWindow::onBuildMesh()
{
    if (!globalMesh) return;
    auto r = MeshGenerator::generate(*globalMesh, itemsPanel->getAllPrimitives());
    if (!r.ok) {
        QMessageBox::warning(this, "Сетка", r.error);
        return;
    }
    graphicPanel->showMesh(globalMesh);
    QMessageBox::information(this, "Сетка построена",
        QString("Размер: %1 × %2 = %3 узлов\nАктивных: %4\nНеактивных: %5")
            .arg(r.nx).arg(r.ny).arg(r.nx * r.ny)
            .arg(r.activeCount).arg(r.inactiveCount));
}

void MainWindow::onExportMesh() {
    if (!globalMesh || globalMesh->isEmpty()) {
        QMessageBox::warning(this, "Экспорт", "Сначала постройте сетку.");
        return;
    }

    auto answer = QMessageBox::question(this, "Экспорт сетки",
        "Вы уверены, что хотите экспортировать текущую сетку?",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    QString selectedFilter;
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить сетку",
        "ind_cell.grd",
        "Бинарный формат (*.grd);;Текстовый формат (*.txt);;Все файлы (*)",
        &selectedFilter);
    if (fileName.isEmpty()) return;

    bool isText = selectedFilter.contains("txt") ||
                  fileName.endsWith(".txt", Qt::CaseInsensitive);

    QFile file(fileName);
    QIODevice::OpenMode mode = QIODevice::WriteOnly;
    if (isText) mode |= QIODevice::Text;

    if (!file.open(mode)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }

    short sNx = static_cast<short>(globalMesh->getNx());
    short sNy = static_cast<short>(globalMesh->getNy());

    auto clean = [](double v) {
        return (std::abs(v) < 1e-9) ? 0.0 : v;
    };

    double xmin = clean(globalMesh->getX0());
    double xmax = clean(xmin + sNx * globalMesh->getDx());

    double ymax = clean(-globalMesh->getY0());
    double ymin = clean(ymax - sNy * globalMesh->getDy());

    double zmin = 0.0;
    double zmax = 0.0;

    if (isText) {
        auto fmt = [](double v) {
            return QString::number(v, 'g', 12);
        };

        QTextStream out(&file);
        out << sNx << " " << sNy << "\n";
        out << fmt(xmin) << " " << fmt(xmax) << "\n";
        out << fmt(ymin) << " " << fmt(ymax) << "\n";

        for (int j = sNy - 1; j >= 0; --j) {
            for (int i = 0; i < sNx; ++i) {
                const MeshNode *node = globalMesh->at(i, j);
                out << (node->isActive ? 1 : 0);
                if (i < sNx - 1) out << " ";
            }
            out << "\n";
        }
    } else {
        file.write("DSBB", 4);
        file.write(reinterpret_cast<const char*>(&sNx), sizeof(short));
        file.write(reinterpret_cast<const char*>(&sNy), sizeof(short));
        file.write(reinterpret_cast<const char*>(&xmin), sizeof(double));
        file.write(reinterpret_cast<const char*>(&xmax), sizeof(double));
        file.write(reinterpret_cast<const char*>(&ymin), sizeof(double));
        file.write(reinterpret_cast<const char*>(&ymax), sizeof(double));
        file.write(reinterpret_cast<const char*>(&zmin), sizeof(double));
        file.write(reinterpret_cast<const char*>(&zmax), sizeof(double));

        for (int j = sNy - 1; j >= 0; --j) {
            for (int i = 0; i < sNx; ++i) {
                const MeshNode *node = globalMesh->at(i, j);
                float zf = node->isActive ? 1.0f : 0.0f;
                file.write(reinterpret_cast<const char*>(&zf), sizeof(float));
            }
        }
    }

    file.close();
    QMessageBox::information(this, "Успех",
        QString("Сетка успешно экспортирована в %1").arg(isText ? "текстовый" : "бинарный"));
}

void MainWindow::onSaveProject() {
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить проект",
        "project.json", "Project files (*.json);;All files (*)");
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".json", Qt::CaseInsensitive)) fileName += ".json";
    saveProject(fileName);
}

void MainWindow::onOpenProject() {
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть проект",
        QString(), "Project files (*.json);;All files (*)");
    if (fileName.isEmpty()) return;
    loadProject(fileName);
}

void MainWindow::onNewProject() {
    auto answer = QMessageBox::question(this, "Новый проект",
        "Очистить текущий проект?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    itemsPanel->clearPrimitives();
    globalMesh->clear();
    globalMesh->setReqNx(20);
    globalMesh->setReqNy(20);

    graphicPanel->buildAll({});
    graphicPanel->showMesh(nullptr);
    settings->showDefaultSettings();
    itemsPanel->setActiveSection(currentSection);
}

void MainWindow::saveProject(const QString &fileName) {
    QJsonObject root;
    root["version"] = 1;

    QJsonArray primArray;
    for (Primitive *p : itemsPanel->getAllPrimitives()) {
        primArray.append(serializePrimitive(p));
    }
    root["primitives"] = primArray;

    QJsonObject meshObj;
    meshObj["reqNx"] = globalMesh->getReqNx();
    meshObj["reqNy"] = globalMesh->getReqNy();
    root["mesh"] = meshObj;

    QJsonDocument doc(root);
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    QMessageBox::information(this, "Сохранено", "Проект сохранён.");
}

void MainWindow::loadProject(const QString &fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл.");
        return;
    }
    QByteArray data = file.readAll();
    file.close();

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(data, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        QMessageBox::critical(this, "Ошибка", "Некорректный формат файла проекта.");
        return;
    }
    QJsonObject root = doc.object();

    QList<Primitive*> loaded;
    QJsonArray primArray = root["primitives"].toArray();
    for (const QJsonValue &v : primArray) {
        Primitive *p = deserializePrimitive(v.toObject());
        if (p) loaded.append(p);
    }

    QJsonObject meshObj = root["mesh"].toObject();
    if (meshObj.contains("reqNx")) globalMesh->setReqNx(meshObj["reqNx"].toInt());
    if (meshObj.contains("reqNy")) globalMesh->setReqNy(meshObj["reqNy"].toInt());

    itemsPanel->loadPrimitives(loaded);

    itemsPanel->setActiveSection(currentSection);
    if (currentSection == "Mesh") {
        settings->showMeshSettings(globalMesh);
    } else {
        settings->showDefaultSettings();
    }

    auto r = MeshGenerator::generate(*globalMesh, itemsPanel->getAllPrimitives());
    if (r.ok) {
        if (currentSection == "Mesh") {
            graphicPanel->showMesh(globalMesh);
        } else {
            graphicPanel->showMesh(nullptr);
        }
    } else {
        globalMesh->clear();
        graphicPanel->showMesh(nullptr);
    }

    QMessageBox::information(this, "Загружено", "Проект успешно загружен.");
}

MainWindow::~MainWindow()
{
    delete globalMesh;
    delete ui;
}