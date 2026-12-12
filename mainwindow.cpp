#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logic/meshModule/meshGenerator.h"

#include <QSplitter>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>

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
    // --- Тулбар геометрии → ItemsPanel ---
    connect(upToolBar, &UpToolBar::squareToolBarActionTriggered,    itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::rectangleToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::circleToolBarActionTriggered,    itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::lineToolBarActionTriggered,      itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::polygonToolBarActionTriggered,   itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::importToolBarActionTriggered,    itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::subtractToolBarActionTriggered,  itemsPanel, &ItemsPanel::performSubtractOperation);

    // --- ItemsPanel ↔ SettingsPanel ---
    connect(itemsPanel, &ItemsPanel::primitiveIsChecked,   settings, &SettingsPanel::processingOfChangedSettingsPanel);
    connect(settings,   &SettingsPanel::labelOfPrimitiveIsChanged, itemsPanel, &ItemsPanel::updateListWidget);
    connect(itemsPanel, &ItemsPanel::noPrimitiveSelected,  settings, &SettingsPanel::clearSettings);

    // --- ItemsPanel → GraphicPanel (пересборка после удаления/вычитания) ---
    connect(itemsPanel, &ItemsPanel::primitivesChanged, this, [this]() {
        graphicPanel->buildAll(itemsPanel->getAllPrimitives());
    });

    // --- SettingsPanel → GraphicPanel (Build all) ---
    connect(settings, &SettingsPanel::buildAllRequested, this, [this]() {
        graphicPanel->buildAll(itemsPanel->getAllPrimitives());
    });

    // --- Синхронизация выделения между списком и графикой ---
    connect(graphicPanel, &GraphicPanel::graphicsSelectionChanged, itemsPanel, &ItemsPanel::selectPrimitives);
    connect(itemsPanel,  &ItemsPanel::listSelectionChanged,        graphicPanel, &GraphicPanel::selectPrimitives);

    // --- Переключение разделов левой панели ---
    connect(leftToolBar, &LeftToolBar::geometryToolBarActionTriggered, this, [this]() {
        itemsPanel->setActiveSection("Geometry");
        settings->showDefaultSettings();
    });
    connect(leftToolBar, &LeftToolBar::meshToolBarActionTriggered, this, [this]() {
        itemsPanel->setActiveSection("Mesh");
        settings->showMeshSettings(globalMesh);
    });

    // --- Кнопка "Построить сетку" ---
    connect(settings, &SettingsPanel::meshBuildRequested, this, &MainWindow::onBuildMesh);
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

MainWindow::~MainWindow()
{
    delete globalMesh;
    delete ui;
}