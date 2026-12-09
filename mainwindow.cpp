#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logic/geometryModule/header/mesh.h"
#include "logic/geometryModule/header/primitive.h"

#include <QSplitter>
#include <QVBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QGroupBox>
#include <QMessageBox>
#include <QDebug>
#include <QPainterPath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Аэродинамика");
    setWindowIcon(QPixmap("icons\\Losmoc.png"));
    setMinimumHeight(600);
    setMinimumWidth(900);
    createMenu();
    createToolBars();
    globalMesh = new Mesh();
    createCentralWidget();

}

void MainWindow::createMenu(){
    menu = new MenuPanel(this);
    setMenuBar(menu);
    connect(menu, &MenuPanel::quitActionTriggered, this, &QApplication::quit);
}

void MainWindow::createToolBars(){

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

void  MainWindow::createCentralWidget(){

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
    mainContainer->setLayout(mainLayout);

    QVBoxLayout *leftWindowLayout = new QVBoxLayout;
    QVBoxLayout *centralWindowLayout = new QVBoxLayout;
    QVBoxLayout *rightWindowLayout = new QVBoxLayout;

    leftWindow->setLayout(leftWindowLayout);
    centralWindow->setLayout(centralWindowLayout);
    rightWindow->setLayout(rightWindowLayout);

    leftWindowLayout->setAlignment(Qt::AlignTop);
    centralWindowLayout->setAlignment(Qt::AlignTop);
    rightWindowLayout->setAlignment(Qt::AlignTop);

    setCentralWidget(mainContainer);

    //####################################### Для leftWindow #######################################

    QLabel *itemsLabel = new QLabel("Элементы", leftWindow);
    itemsLabel->setAlignment(Qt::AlignHCenter);
    itemsLabel->setFont(QFont("Times New Roman", 18));

    itemsPanel = new ItemsPanel(leftWindow);

    leftWindowLayout->addWidget(itemsLabel);
    leftWindowLayout->addWidget(itemsPanel);

    connect(upToolBar, &UpToolBar::squareToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::rectangleToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::circleToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::lineToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::polygonToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);
    connect(upToolBar, &UpToolBar::importToolBarActionTriggered, itemsPanel, &ItemsPanel::addPrimitive);

    connect(upToolBar, &UpToolBar::subtractToolBarActionTriggered, itemsPanel, &ItemsPanel::performSubtractOperation);

    //##############################################################################################

    //####################################### Для centralWindow #######################################

    QLabel *settingsLabel = new QLabel("Настройки", centralWindow);
    settingsLabel->setAlignment(Qt::AlignHCenter);
    settingsLabel->setFont(QFont("Times New Roman", 18));

    settings = new SettingsPanel(centralWindow);

    centralWindowLayout->addWidget(settingsLabel);
    centralWindowLayout->addWidget(settings);

    //смена элемента в списке изменяет окно с настройками
    connect(itemsPanel, &ItemsPanel::primitiveIsChecked, settings, &SettingsPanel::processingOfChangedSettingsPanel);
    //изменение названия примитива в настройках обновляет содержимое списка элементов
    connect(settings, &SettingsPanel::labelOfPrimitiveIsChanged, itemsPanel, &ItemsPanel::updateListWidget);

    //обработка удаления примитива

    // Пустой список → очистить панель настроек
    connect(itemsPanel, &ItemsPanel::noPrimitiveSelected,settings, &SettingsPanel::clearSettings);

    // Удалили примитив → пересобрать графику
    connect(itemsPanel, &ItemsPanel::primitivesChanged,this, [this]() {graphicPanel->buildAll(itemsPanel->getAllPrimitives());});

    //##############################################################################################



    //####################################### Для rightWindow #######################################

    QLabel *graphicsLabel = new QLabel("Графическое окно", rightWindow);
    graphicsLabel->setAlignment(Qt::AlignHCenter);
    graphicsLabel->setFont(QFont("Times New Roman", 18));

    graphicPanel = new GraphicPanel(rightWindow);
    LogPanel *logPanel = new LogPanel(rightWindow);

    rightWindowLayout->addWidget(graphicsLabel);
    rightWindowLayout->addWidget(graphicPanel);
    rightWindowLayout->addWidget(logPanel);

    connect(settings, &SettingsPanel::buildAllRequested,this, [this]() {graphicPanel->buildAll(itemsPanel->getAllPrimitives());});
    connect(graphicPanel, &GraphicPanel::graphicsSelectionChanged, itemsPanel, &ItemsPanel::selectPrimitives);
    connect(itemsPanel, &ItemsPanel::listSelectionChanged, graphicPanel, &GraphicPanel::selectPrimitives);

    // Переключение на раздел "Сетка"
    connect(leftToolBar, &LeftToolBar::meshToolBarActionTriggered,
            this, [this]() {
                itemsPanel->setActiveSection("Mesh");
                settings->showMeshSettings(globalMesh);
            });

    // Переключение на раздел "Геометрия"
    connect(leftToolBar, &LeftToolBar::geometryToolBarActionTriggered,this, [this]() {
                itemsPanel->setActiveSection("Geometry");
                settings->showDefaultSettings();
            });

    // Кнопка "Построить сетку" в настройках → обработчик
    connect(settings, &SettingsPanel::meshBuildRequested, this, &MainWindow::onBuildMesh);

    //##############################################################################################
}

void MainWindow::onBuildMesh() {
    if (!globalMesh) return;

    // 1. Собираем все области
    QList<Primitive*> all = itemsPanel->getAllPrimitives();
    QList<Primitive*> domains;
    for (Primitive *p : all)
        if (p->getClassType() == "Область") domains.append(p);

    if (domains.isEmpty()) {
        QMessageBox::warning(this, "Сетка",
            "Нет расчётных областей. Сначала создайте Область (Вычитание).");
        return;
    }

    // 2. Общий bounding box
    QRectF bbox;
    for (Primitive *d : domains) {
        QPainterPath path = d->getPath();
        if (path.isEmpty()) continue;
        bbox = bbox.isNull() ? path.boundingRect() : bbox.united(path.boundingRect());
    }
    if (bbox.isNull() || bbox.isEmpty()) {
        QMessageBox::warning(this, "Сетка", "Области пусты (нулевой размер).");
        return;
    }

    const double dx = globalMesh->getDx();
    const double dy = globalMesh->getDy();
    if (dx <= 0 || dy <= 0) return;

    // 3. Оценка количества узлов (защита от зависания)
    double nx = std::ceil(bbox.width()  / dx) + 1;
    double ny = std::ceil(bbox.height() / dy) + 1;
    double estimate = nx * ny;
    if (estimate > 500000) {
        QMessageBox::warning(this, "Слишком мелкая сетка",
            QString("Ожидается %1 узлов — больше 500 000.\n"
                    "Увеличьте шаг dx/dy или уменьшите область.").arg((int)estimate));
        return;
    }

    // 4. Генерация узлов
    QList<MeshNode> nodes;
    int activeCount = 0, inactiveCount = 0;
    nodes.reserve((int)estimate);

    for (double x = bbox.left(); x <= bbox.right() + dx * 0.5; x += dx) {
        for (double y = bbox.top(); y <= bbox.bottom() + dy * 0.5; y += dy) {
            QPointF pt(x, y);
            bool isActive = false;
            for (Primitive *d : domains) {
                if (d->getPath().contains(pt)) {
                    isActive = true;
                    break;
                }
            }
            nodes.append({x, y, isActive});
            if (isActive) activeCount++; else inactiveCount++;
        }
    }

    globalMesh->setNodes(nodes);
    qDebug() << "Mesh generated:" << nodes.size() << "nodes,"
             << activeCount << "active," << inactiveCount << "inactive";

    // 5. Рисуем
    graphicPanel->showMesh(globalMesh);

    // 6. Показываем итог пользователю
    QMessageBox::information(this, "Сетка построена",
        QString("Всего узлов: %1\n"
                "Активных (расчётные): %2\n"
                "Неактивных (внутри отверстий): %3")
            .arg(nodes.size())
            .arg(activeCount)
            .arg(inactiveCount));
}

MainWindow::~MainWindow()
{
    delete ui;
}
