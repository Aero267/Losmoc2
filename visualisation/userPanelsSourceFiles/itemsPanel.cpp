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
#include <QIcon>
#include <functional>
#include <QVector>

static QIcon defaultIconForPrimitive(Primitive *p) {
    if (!p) return QIcon();
    PrimitiveType t = p->primitiveType();
    if (t == PrimitiveType::Domain) {
        Domain *d = dynamic_cast<Domain*>(p);
        if (d && d->getBasePrimitive()) t = d->getBasePrimitive()->primitiveType();
    }
    switch (t) {
        case PrimitiveType::Square:    return QIcon("icons/geometry/square.png");
        case PrimitiveType::Rectangle: return QIcon("icons/geometry/rectangle.png");
        case PrimitiveType::Circle:    return QIcon("icons/geometry/circle.png");
        case PrimitiveType::Line:      return QIcon("icons/geometry/line.png");
        case PrimitiveType::Polygon:   return QIcon("icons/geometry/polygon.png");
        default:                       return QIcon();
    }
}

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

    itemsListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(itemsListWidget, &QListWidget::customContextMenuRequested,
            this, &ItemsPanel::showContextMenu);

    QShortcut *deleteShortcut = new QShortcut(QKeySequence::Delete, itemsListWidget);
    connect(deleteShortcut, &QShortcut::activated,
            this, &ItemsPanel::deleteSelectedPrimitive);
}

void ItemsPanel::showContextMenu(const QPoint &pos){
    QListWidgetItem *item = itemsListWidget->itemAt(pos);
    if (!item) return;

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

    Primitive *toDelete = geometryItemsList[index];
    const QString name = toDelete->getLabel();

    QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        "Удаление примитива",
        QString("Удалить «%1»?").arg(name),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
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
            if (item)
                item->setText(geometryItemsList[i]->getLabel());
        }
}

void ItemsPanel::changePrimitiveName(QListWidgetItem *item){
    if (!item) return;
    int index = itemsListWidget->row(item);
    if (index < 0 || index >= geometryItemsList.size()) return;
    geometryItemsList[index]->setLabel(item->text());
}

void ItemsPanel::addPrimitive(const QString &text, const QIcon &icon) {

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

    if (p1->primitiveType() == PrimitiveType::Line ||
        p2->primitiveType() == PrimitiveType::Line) {
        QMessageBox::warning(this, "Ошибка", "Линии не имеют площади.");
        return;
    }

    if (p1->primitiveType() == PrimitiveType::Domain &&
        p2->primitiveType() == PrimitiveType::Domain) {
        QMessageBox::warning(this, "Ошибка",
            "Вычитание области из области пока не поддерживается.");
        return;
    }

    QPainterPath path1 = p1->getPath();
    QPainterPath path2 = p2->getPath();
    if (path1.isEmpty() || path2.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
            "Одна из фигур имеет нулевую площадь. Задайте размеры и нажмите Build all.");
        return;
    }

    Primitive *base = nullptr;
    Primitive *subtrahend = nullptr;
    QString newDomainName;

    if (p1->primitiveType() == PrimitiveType::Domain) {
        base = p1; subtrahend = p2;
        newDomainName = p1->getLabel();
    } else if (p2->primitiveType() == PrimitiveType::Domain) {
        base = p2; subtrahend = p1;
        newDomainName = p2->getLabel();
    } else {
        QRectF bb1 = path1.boundingRect();
        QRectF bb2 = path2.boundingRect();
        double area1 = bb1.width() * bb1.height();
        double area2 = bb2.width() * bb2.height();
        base       = (area1 >= area2) ? p1 : p2;
        subtrahend = (area1 >= area2) ? p2 : p1;
    }

    Primitive *newBase = nullptr;
    QList<Primitive*> newSubs;

    if (base->primitiveType() == PrimitiveType::Domain) {
        Domain *baseDom = dynamic_cast<Domain*>(base);
        newBase = baseDom->getBasePrimitive();
        newSubs = baseDom->getSubtractedPrimitives();

        if (newBase) newBase->setParent(nullptr);
        for (Primitive *s : newSubs) if (s) s->setParent(nullptr);
    } else {
        newBase = base;
    }
    newSubs.append(subtrahend);

    if (!newBase || newBase->getPath().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Базовая фигура пуста.");
        return;
    }

    if (newDomainName.isEmpty()) {
        int domainCount = 0;
        for (Primitive *p : geometryItemsList)
            if (p->primitiveType() == PrimitiveType::Domain) domainCount++;
        newDomainName = QString("Область %1").arg(domainCount + 1);
    }

    Domain *newDomain = new Domain(newDomainName, QPainterPath());
    newDomain->setSourcePrimitives(newBase, newSubs);
    newDomain->rebuildPath();

    if (newDomain->getPath().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Результат вычитания пуст.");
        delete newDomain;
        return;
    }

    itemsListWidget->blockSignals(true);

    int highIndex = qMax(index1, index2);
    int lowIndex  = qMin(index1, index2);

    Primitive *old1 = geometryItemsList.takeAt(highIndex);
    delete itemsListWidget->takeItem(highIndex);

    Primitive *old2 = geometryItemsList.takeAt(lowIndex);
    delete itemsListWidget->takeItem(lowIndex);

    if (old1 && old1->primitiveType() == PrimitiveType::Domain) old1->deleteLater();
    if (old2 && old2->primitiveType() == PrimitiveType::Domain) old2->deleteLater();

    geometryItemsList.append(newDomain);
    itemIcons.insert(newDomain, itemIcons.value(base));

    QListWidgetItem *newItem = new QListWidgetItem(newDomain->getLabel());
    newItem->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    itemsListWidget->addItem(newItem);

    itemsListWidget->blockSignals(false);

    itemsListWidget->setCurrentItem(newItem);
    emit primitivesChanged();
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
    itemsListWidget->blockSignals(true);
    itemsListWidget->clearSelection();
    for (Primitive *p : primitives) {
        int index = geometryItemsList.indexOf(p);
        if (index >= 0 && itemsListWidget->item(index)) {
            itemsListWidget->item(index)->setSelected(true);
        }
    }
    itemsListWidget->blockSignals(false);

    if (!primitives.isEmpty()) {
        int idx = geometryItemsList.indexOf(primitives.last());
        if (idx >= 0) itemsListWidget->setCurrentRow(idx);
    }
}

void ItemsPanel::setActiveSection(const QString &section) {
    itemsListWidget->blockSignals(true);
    itemsListWidget->clear();

    if (section == "Geometry") {
        for (Primitive *p : geometryItemsList) {
            QIcon icon = itemIcons.value(p);
            QListWidgetItem *item = new QListWidgetItem(icon, p->getLabel());
            item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            itemsListWidget->addItem(item);
        }
    }

    itemsListWidget->blockSignals(false);

    emit noPrimitiveSelected();
}

void ItemsPanel::clearPrimitives() {
    itemsListWidget->blockSignals(true);
    qDeleteAll(geometryItemsList);
    geometryItemsList.clear();
    itemIcons.clear();
    itemsListWidget->clear();
    itemsListWidget->blockSignals(false);
}

void ItemsPanel::loadPrimitives(const QList<Primitive*> &prims) {
    clearPrimitives();
    itemsListWidget->blockSignals(true);
    for (Primitive *p : prims) {
        if (!p) continue;
        geometryItemsList.append(p);
        QIcon icon = defaultIconForPrimitive(p);
        itemIcons.insert(p, icon);
        QListWidgetItem *item = new QListWidgetItem(icon, p->getLabel());
        item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        itemsListWidget->addItem(item);
    }
    itemsListWidget->blockSignals(false);
    emit primitivesChanged();
}

ItemsPanel::~ItemsPanel() {
    qDeleteAll(geometryItemsList);
    geometryItemsList.clear();
}