#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logic/meshModule/meshGenerator.h"

#include <QSplitter>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QDataStream> // Не обязательно, можно писать через reinterpret_cast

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

    // Задаем начальные размеры панелей (в пикселях)
    splitter->setSizes({ 250, 350, 800 });

    // Запрещаем панелям полностью сворачиваться в ноль при перетаскивании
    splitter->setChildrenCollapsible(false);

    // Даем правой панели (индекс 2) приоритет при растягивании окна,
    // чтобы графическое окно занимало всё свободное место
    splitter->setStretchFactor(0, 0); // Левая - фиксированная
    splitter->setStretchFactor(1, 0); // Центральная - фиксированная
    splitter->setStretchFactor(1.5, 1); // Правая - растягивается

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
        graphicPanel->showMesh(nullptr); // <--- Скрываем сетку
    });

    connect(leftToolBar, &LeftToolBar::meshToolBarActionTriggered, this, [this]() {
        itemsPanel->setActiveSection("Mesh");
        settings->showMeshSettings(globalMesh);
        if (globalMesh && !globalMesh->isEmpty()) {
            graphicPanel->showMesh(globalMesh); // <--- Показываем сетку, если она построена
        }
    });

    // --- Кнопка "Построить сетку" ---
    connect(settings, &SettingsPanel::meshBuildRequested, this, &MainWindow::onBuildMesh);
    // --- Кнопка "Экспортировать сетку" ---
    connect(settings, &SettingsPanel::exportMeshRequested, this, &MainWindow::onExportMesh);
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

    // 1. Подтверждение
    auto answer = QMessageBox::question(this, "Экспорт сетки",
        "Вы уверены, что хотите экспортировать текущую сетку?",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    // 2. Диалог выбора файла с фильтрами форматов
    QString selectedFilter;
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить сетку",
        "ind_cell.grd",
        "Бинарный формат (*.grd);;Текстовый формат (*.txt);;Все файлы (*)",
        &selectedFilter);
    if (fileName.isEmpty()) return;

    // Определяем, какой формат выбран (по фильтру или по расширению)
    bool isText = selectedFilter.contains("txt") || fileName.endsWith(".txt", Qt::CaseInsensitive);

    // 3. Открываем файл (добавляем флаг Text для текстового режима)
    QFile file(fileName);
    QIODevice::OpenMode mode = QIODevice::WriteOnly;
    if (isText) mode |= QIODevice::Text;

    if (!file.open(mode)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }

    short sNx = static_cast<short>(globalMesh->getNx());
    short sNy = static_cast<short>(globalMesh->getNy());

    double xmin = globalMesh->getX0();
    double xmax = xmin + (sNx - 1) * globalMesh->getDx();

    // Инверсия Y: в сцене Y растет вниз, а в модели (и файле) — вверх
    double ymax = -globalMesh->getY0();
    double ymin = ymax - (sNy - 1) * globalMesh->getDy();

    double zmin = 0.0;
    double zmax = 0.0;

    if (isText) {
        // --- ТЕКСТОВЫЙ ФОРМАТ ---
        QTextStream out(&file);
        out << sNx << " " << sNy << "\n";
        out << xmin << " " << xmax << "\n";
        out << ymin << " " << ymax << "\n";

        // Массив (0 или 1)
        for (int j = 0; j < sNy; ++j) {
            for (int i = 0; i < sNx; ++i) {
                const MeshNode *node = globalMesh->at(i, j);
                out << (node->isActive ? 1 : 0);
                if (i < sNx - 1) out << " ";
            }
            out << "\n"; // Перенос строки после каждого ряда по X
        }
    } else {
        // --- БИНАРНЫЙ ФОРМАТ (как у научрука) ---
        file.write("DSBB", 4);
        file.write(reinterpret_cast<const char*>(&sNx), sizeof(short));
        file.write(reinterpret_cast<const char*>(&sNy), sizeof(short));
        file.write(reinterpret_cast<const char*>(&xmin), sizeof(double));
        file.write(reinterpret_cast<const char*>(&xmax), sizeof(double));
        file.write(reinterpret_cast<const char*>(&ymin), sizeof(double));
        file.write(reinterpret_cast<const char*>(&ymax), sizeof(double));
        file.write(reinterpret_cast<const char*>(&zmin), sizeof(double));
        file.write(reinterpret_cast<const char*>(&zmax), sizeof(double));

        for (int j = 0; j < sNy; ++j) {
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

MainWindow::~MainWindow()
{
    delete globalMesh;
    delete ui;
}