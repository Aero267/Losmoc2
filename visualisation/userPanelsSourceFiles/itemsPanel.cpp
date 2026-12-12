#include "..\\userPanelsHeaderFiles\\itemsPanel.h"
#include "..\\..\\logic\\geometryModule\\header\\square.h"
#include "..\\..\\logic\\geometryModule\\header\\rectangle.h"
#include "..\\..\\logic\\geometryModule\\header\\circle.h"
#include "..\\..\\logic\\geometryModule\\header\\line.h"
#include "..\\..\\logic\\geometryModule\\header\\polygon.h"
#include "..\\..\\logic\\geometryModule\\header\\domain.h"

#include <QPainterPath>
#include <QVBoxLayout>
#include <QMenu>
#include <QShortcut>
#include <QMessageBox>
#include <functional>
#include <QVector>

ItemsPanel::ItemsPanel(QWidget *parent):QWidget(parent){
    setupUI();
}

void ItemsPanel::setupUI(){

    QVBoxLayout *itemsPanelLayout = new QVBoxLayout();
    this->setLayout(itemsPanelLayout);

    itemsListWidget = new LosmocListWidget(this);
    itemsListWidget->setMinimumSize(QSize(200, 650));
    itemsListWidget->setSelectionMode(QListWidget::ExtendedSelection);

    itemsPanelLayout->addWidget(itemsListWidget);

    connect(itemsListWidget, &QListWidget::currentItemChanged, this, &ItemsPanel::itemIsChecked);
    connect(itemsListWidget, &QListWidget::itemChanged, this, &ItemsPanel::changePrimitiveName);
    connect(itemsListWidget, &QListWidget::itemSelectionChanged, this, &ItemsPanel::onListSelectionChanged);

    setupContextMenu();
}

void ItemsPanel::setupContextMenu(){

    // Правый клик → «Удалить»
    itemsListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(itemsListWidget, &QListWidget::customContextMenuRequested,
            this, &ItemsPanel::showContextMenu);

    // Delete на выделенном элементе
    QShortcut *deleteShortcut = new QShortcut(QKeySequence::Delete, itemsListWidget);
    connect(deleteShortcut, &QShortcut::activated,
            this, &ItemsPanel::deleteSelectedPrimitive);
}

void ItemsPanel::showContextMenu(const QPoint &pos){
    QListWidgetItem *item = itemsListWidget->itemAt(pos);
    if (!item) return;

    // Явно подсвечиваем элемент, по которому кликнули
    itemsListWidget->setCurrentItem(item);

    QMenu menu(this);
    QAction *deleteAction = menu.addAction("Удалить");
    deleteAction->setShortcut(QKeySequence::Delete);

    QAction *chosen = menu.exec(itemsListWidget->viewport()->mapToGlobal(pos));
    if (chosen == deleteAction) {
        deletePrimitive(item);
    }
}

void ItemsPanel::deleteSelectedPrimitive(){
    deletePrimitive(itemsListWidget->currentItem());
}

void ItemsPanel::deletePrimitive(QListWidgetItem *item){
    if (!item) return;

    int index = itemsListWidget->row(item);
    if (index < 0 || index >= geometryItemsList.size()) return;

    // Подтверждение удаления
    Primitive *toDelete = geometryItemsList[index];
    const QString name = toDelete->getLabel();

    QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        "Удаление примитива",
        QString("Удалить «%1»?").arg(name),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No                // по умолчанию — «Нет» (безопасно от случайного Enter)
    );

    if (answer != QMessageBox::Yes) return;

    const bool deletingCurrent = (itemsListWidget->currentItem() == item);

    itemsListWidget->blockSignals(true);

    Primitive *p = geometryItemsList.takeAt(index);
    delete itemsListWidget->takeItem(index);
    delete p;

    itemsListWidget->blockSignals(false);

    if (itemsListWidget->count() == 0) {
        emit noPrimitiveSelected();
    } else if (deletingCurrent) {
        int newRow = qMin(index, itemsListWidget->count() - 1);

        itemsListWidget->blockSignals(true);
        itemsListWidget->setCurrentRow(newRow);
        itemsListWidget->blockSignals(false);

        QListWidgetItem *newCurrent = itemsListWidget->currentItem();
        if (newCurrent) itemIsChecked(newCurrent, nullptr);
    }

    emit primitivesChanged();
}

void ItemsPanel::updateListWidget(){
    if(geometryItemsList.size() != 0)
        for(int i = 0; i < geometryItemsList.size(); i++){
            QListWidgetItem *item = itemsListWidget->item(i);
            if (item) // <--- ДОБАВИТЬ ЭТУ ПРОВЕРКУ
                item->setText(geometryItemsList[i]->getLabel());
        }
}

void ItemsPanel::changePrimitiveName(QListWidgetItem *item){
    if (!item) return;
    int index = itemsListWidget->row(item);
    if (index < 0 || index >= geometryItemsList.size()) return;   // защита
    geometryItemsList[index]->setLabel(item->text());
}

void ItemsPanel::addPrimitive(const QString &text, const QIcon &icon) {

    // Таблица фабрик: имя на тулбаре → тип → конструктор
    struct Factory {
        QString typeName;
        PrimitiveType type;
        std::function<Primitive*(const QString&)> create;
    };

    static const QVector<Factory> factories = {
        {"Квадрат", PrimitiveType::Square,
         [](const QString &n) { return static_cast<Primitive*>(new Square(n)); }},
        {"Прямоугольник", PrimitiveType::Rectangle,
         [](const QString &n) { return static_cast<Primitive*>(new Rectangle(n)); }},
        {"Круг", PrimitiveType::Circle,
         [](const QString &n) { return static_cast<Primitive*>(new Circle(n)); }},
        {"Линия", PrimitiveType::Line,
         [](const QString &n) { return static_cast<Primitive*>(new Line(n)); }},
        {"Полигон", PrimitiveType::Polygon,
         [](const QString &n) { return static_cast<Primitive*>(new Polygon(n)); }},
    };

    for (const Factory &f : factories) {
        if (f.typeName != text) continue;

        // Считаем существующие примитивы этого типа для имени «N+1»
        int count = 0;
        for (Primitive *p : geometryItemsList)
            if (p->primitiveType() == f.type) count++;

        Primitive *primitive = f.create(QString("%1 %2").arg(f.typeName).arg(count + 1));
        geometryItemsList.append(primitive);
        itemIcons.insert(primitive, icon);

        QListWidgetItem *item = new QListWidgetItem(icon, primitive->getLabel());
        item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        itemsListWidget->addItem(item);
        itemsListWidget->setCurrentItem(item);
        return;
    }

    // Сюда попадаем, если с тулбара пришёл неизвестный text
    // (например, если добавите кнопку без записи в таблице).
}

void ItemsPanel::itemIsChecked(QListWidgetItem *current, QListWidgetItem *previous){

    Q_UNUSED(previous);
    if (!current) return;

    int index = itemsListWidget->row(current);
    if (index < 0 || index >= geometryItemsList.size()) return;

    emit primitiveIsChecked(geometryItemsList[index]);
}

void ItemsPanel::performSubtractOperation() {
    QList<QListWidgetItem*> selectedItems = itemsListWidget->selectedItems();

    if (selectedItems.size() != 2) {
        QMessageBox::warning(this, "Ошибка",
            "Для операции вычитания необходимо выделить ровно 2 элемента.");
        return;
    }

    int index1 = itemsListWidget->row(selectedItems[0]);
    int index2 = itemsListWidget->row(selectedItems[1]);
    if (index1 < 0 || index1 >= geometryItemsList.size()) return;
    if (index2 < 0 || index2 >= geometryItemsList.size()) return;

    Primitive *p1 = geometryItemsList[index1];
    Primitive *p2 = geometryItemsList[index2];

    if (p1->primitiveType() == PrimitiveType::Line || p2->primitiveType() == PrimitiveType::Line) {
        QMessageBox::warning(this, "Ошибка", "Линии не имеют площади.");
        return;
    }

    QPainterPath path1 = p1->getPath();
    QPainterPath path2 = p2->getPath();

    if (path1.isEmpty() || path2.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
            "Одна из фигур имеет нулевую площадь. Задайте размеры и нажмите Build all.");
        return;
    }

    // Определяем Базу (из чего вычитаем) и Вычитаемое
    Primitive *base = nullptr;
    Primitive *subtrahend = nullptr;
    QString newDomainName;

    // Если одна из фигур — Область, то именно она является базой
    if (p1->primitiveType() == PrimitiveType::Domain && p2->primitiveType() != PrimitiveType::Domain) {
        base = p1;
        subtrahend = p2;
        newDomainName = p1->getLabel(); // Наследуем имя области
    }
    else if (p2->primitiveType() == PrimitiveType::Domain && p1->primitiveType() != PrimitiveType::Domain) {
        base = p2;
        subtrahend = p1;
        newDomainName = p2->getLabel();
    }
    else {
        // Если обе фигуры Области (или обе простые), вычитаем меньшую из большей
        QRectF bb1 = path1.boundingRect();
        QRectF bb2 = path2.boundingRect();
        double area1 = bb1.width() * bb1.height();
        double area2 = bb2.width() * bb2.height();

        base       = (area1 >= area2) ? p1 : p2;
        subtrahend = (area1 >= area2) ? p2 : p1;

        if (base->primitiveType() == PrimitiveType::Domain) {
            newDomainName = base->getLabel();
        }
    }

    // Увеличиваем фигуры в 1000 раз перед вычитанием,
    // чтобы Qt сгенерировал очень много точек и круг остался кругом, а не октагоном.
    QTransform scaleUp;
    scaleUp.scale(1000.0, 1000.0);
    QTransform scaleDown;
    scaleDown.scale(0.001, 0.001);

    QPainterPath result = scaleDown.map(
        scaleUp.map(base->getPath()).subtracted(scaleUp.map(subtrahend->getPath()))
    );

    if (result.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
            "Результат вычитания пуст (фигура полностью перекрыла область?).");
        return;
    }

    // Если имя не унаследовано от старой области, генерируем новое
    if (newDomainName.isEmpty()) {
        int domainCount = 0;
        for (Primitive *p : geometryItemsList)
            if (p->primitiveType() == PrimitiveType::Domain) domainCount++;
        newDomainName = QString("Область %1").arg(domainCount + 1);
    }

    Domain *newDomain = new Domain(newDomainName, result);

    // Удаляем старые примитивы, добавляем новую область
    itemsListWidget->blockSignals(true);

    int highIndex = qMax(index1, index2);
    int lowIndex  = qMin(index1, index2);

    Primitive *old1 = geometryItemsList.takeAt(highIndex);
    delete itemsListWidget->takeItem(highIndex);
    old1->deleteLater();

    Primitive *old2 = geometryItemsList.takeAt(lowIndex);
    delete itemsListWidget->takeItem(lowIndex);
    old2->deleteLater();

    geometryItemsList.append(newDomain);

    // Наследуем иконку от базовой фигуры
    itemIcons.insert(newDomain, itemIcons.value(base));

    QListWidgetItem *newItem = new QListWidgetItem(newDomain->getLabel());
    newItem->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    itemsListWidget->addItem(newItem);

    itemsListWidget->blockSignals(false);

    itemsListWidget->setCurrentItem(newItem); // вызовет itemIsChecked → настройки
    emit primitivesChanged();                  // пересоберет графику
}

void ItemsPanel::onListSelectionChanged() {
    QList<Primitive*> selected;
    for (QListWidgetItem *item : itemsListWidget->selectedItems()) {
        int index = itemsListWidget->row(item);
        if (index >= 0 && index < geometryItemsList.size()) {
            selected.append(geometryItemsList[index]);
        }
    }
    emit listSelectionChanged(selected);
}

void ItemsPanel::selectPrimitives(const QList<Primitive*> &primitives) {
    itemsListWidget->blockSignals(true); // Блокируем сигналы, чтобы избежать зацикливания
    itemsListWidget->clearSelection();
    for (Primitive *p : primitives) {
        int index = geometryItemsList.indexOf(p);
        if (index >= 0 && itemsListWidget->item(index)) {
            itemsListWidget->item(index)->setSelected(true);
        }
    }
    itemsListWidget->blockSignals(false);

    // Обновляем панель настроек на последний выбранный элемент
    if (!primitives.isEmpty()) {
        int idx = geometryItemsList.indexOf(primitives.last());
        if (idx >= 0) itemsListWidget->setCurrentRow(idx);
    }
}

void ItemsPanel::setActiveSection(const QString &section) {
    itemsListWidget->blockSignals(true);
    itemsListWidget->clear();

    if (section == "Geometry") {
        // Восстанавливаем список из сохраненных данных
        for (Primitive *p : geometryItemsList) {
            QIcon icon = itemIcons.value(p); // Берем сохраненную иконку
            QListWidgetItem *item = new QListWidgetItem(icon, p->getLabel());
            item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            itemsListWidget->addItem(item);
        }
    }
    // Если section == "Mesh", список остается пустым.

    itemsListWidget->blockSignals(false);

    // Сбрасываем панель настроек на дефолтную при смене раздела
    emit noPrimitiveSelected();
}

ItemsPanel::~ItemsPanel() {
    qDeleteAll(geometryItemsList);
    geometryItemsList.clear();
}