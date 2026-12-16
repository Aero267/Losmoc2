#include "..\\userPanelsHeaderFiles\\settingsPanel.h"
#include "..\\..\\logic\\geometryModule\\header\\square.h"
#include "..\\..\\logic\\geometryModule\\header\\rectangle.h"
#include "..\\..\\logic\\geometryModule\\header\\circle.h"
#include "..\\..\\logic\\geometryModule\\header\\line.h"
#include "..\\..\\logic\\geometryModule\\header\\polygon.h"
#include "..\\..\\logic\\geometryModule\\header\\domain.h"
#include "..\\..\\logic\\geometryModule\\header\\mesh.h"

#include <QVBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QIcon>
#include <QTableWidget>
#include <QHeaderView>
#include <cmath>

SettingsPanel::SettingsPanel(QWidget *parent): QWidget(parent) {
    setupUI();
}

void SettingsPanel::setupUI() {
    QVBoxLayout *settingsPanelLayout = new QVBoxLayout(this);
    this->setLayout(settingsPanelLayout);

    groupBox = new QGroupBox(this);
    groupBoxLayout = new QGridLayout(groupBox);
    groupBoxLayout->setAlignment(Qt::AlignTop);
    groupBox->setLayout(groupBoxLayout);

    settingsPanelLayout->addWidget(groupBox);

    groupBox->setMinimumWidth(300);
    groupBox->setMinimumHeight(650);

    addInfoRow("Панель настроек", Qt::AlignCenter);
}

void SettingsPanel::clearGroupBox() {
    QLayoutItem *item;
    while ((item = groupBoxLayout->takeAt(0)) != nullptr) {
        if (QWidget *w = item->widget()) delete w;
        delete item;
    }
    currentRow = 0;
}

// ============================================================================
// Хелперы
// ============================================================================

void SettingsPanel::addHeader(const QString &title, BuildAction build,
                               const QString &buttonText, const QString &buttonIcon) {
    QLabel *titleLabel = new QLabel(title, groupBox);
    titleLabel->setFont(QFont("Segoe UI", 15));
    groupBoxLayout->addWidget(titleLabel, currentRow, 0);

    if (build != BuildAction::None) {
        LosmocPushButton *btn = new LosmocPushButton(buttonText, groupBox);
        btn->setObjectName("buildButton");
        if (!buttonIcon.isEmpty()) {
            QIcon icon(buttonIcon);
            if (!icon.isNull()) btn->setIcon(icon);
        }
        groupBoxLayout->addWidget(btn, currentRow, 1);

        connect(btn, &QPushButton::clicked, this, [this, build]() {
            if      (build == BuildAction::Geometry) emit buildAllRequested();
            else if (build == BuildAction::Mesh)     emit meshBuildRequested();
        });
    }
    currentRow++;
}

void SettingsPanel::addNameRow(const QString &value,
                                std::function<void(const QString &)> onChange) {
    QLabel *lbl = new QLabel("Название:", groupBox);
    QLineEdit *edit = new QLineEdit(value, groupBox);
    groupBoxLayout->addWidget(lbl, currentRow, 0);
    groupBoxLayout->addWidget(edit, currentRow, 1);

    connect(edit, &QLineEdit::textChanged, this,
            [this, onChange](const QString &t) {
                if (onChange) onChange(t);
                emit labelOfPrimitiveIsChanged();
            });
    currentRow++;
}

void SettingsPanel::addComboRow(const QString &label, const QStringList &items,
                                 const QString &current,
                                 std::function<void(const QString &)> onChange) {
    QLabel *lbl = new QLabel(label, groupBox);
    QComboBox *combo = new QComboBox(groupBox);
    combo->addItems(items);
    combo->setCurrentText(current);

    groupBoxLayout->addWidget(lbl, currentRow, 0);
    groupBoxLayout->addWidget(combo, currentRow, 1);

    connect(combo, &QComboBox::currentTextChanged, this,
            [this, onChange](const QString &t) {
                if (onChange) onChange(t);
                notifySourceChanged();
            });
    currentRow++;
}

void SettingsPanel::addSpinRow(const QString &label, double value,
                                double min, double max, int decimals,
                                std::function<void(double)> onChange,
                                const QString &suffix) {
    QLabel *lbl = new QLabel(label, groupBox);
    QDoubleSpinBox *spin = new QDoubleSpinBox(groupBox);
    spin->setRange(min, max);
    spin->setDecimals(decimals);
    if (!suffix.isEmpty()) spin->setSuffix(" " + suffix);
    spin->setValue(value);

    groupBoxLayout->addWidget(lbl, currentRow, 0);
    groupBoxLayout->addWidget(spin, currentRow, 1);

    connect(spin, &QDoubleSpinBox::valueChanged, this,
            [this, onChange](double v) {
                if (onChange) onChange(v);
                notifySourceChanged();
            });
    currentRow++;
}

void SettingsPanel::addInfoRow(const QString &text, Qt::Alignment align) {
    QLabel *lbl = new QLabel(text, groupBox);
    lbl->setWordWrap(true);
    lbl->setAlignment(align);
    groupBoxLayout->addWidget(lbl, currentRow, 0, 1, 2);
    currentRow++;
}

void SettingsPanel::addBackToDomainRow() {
    if (!editingDomain) return;

    LosmocPushButton *back = new LosmocPushButton("← Назад к области", groupBox);
    groupBoxLayout->addWidget(back, currentRow, 0, 1, 2);
    currentRow++;

    connect(back, &QPushButton::clicked, this, &SettingsPanel::returnToDomainSettings);

    QLabel *editLabel = new QLabel(
        QString("Редактирование части области: %1").arg(editingDomain->getLabel()), groupBox);
    editLabel->setWordWrap(true);
    editLabel->setAlignment(Qt::AlignCenter);
    groupBoxLayout->addWidget(editLabel, currentRow, 0, 1, 2);
    currentRow++;
}

void SettingsPanel::notifySourceChanged() {
    if (editingDomain) {
        editingDomain->rebuildPath();
        emit geometryChanged();
    }
}

// ============================================================================
// Диспетчер
// ============================================================================

void SettingsPanel::processingOfChangedSettingsPanel(Primitive *primitive) {
    if (!primitive) return;
    editingDomain = nullptr;  // Сбрасываем при выборе нового элемента в списке

    switch (primitive->primitiveType()) {
    case PrimitiveType::Square:    addSquarePrimitiveSettings(primitive); break;
    case PrimitiveType::Rectangle: addRectanglePrimitiveSettings(primitive); break;
    case PrimitiveType::Circle:    addCirclePrimitiveSettings(primitive); break;
    case PrimitiveType::Line:      addLinePrimitiveSettings(primitive); break;
    case PrimitiveType::Polygon:   addPolygonPrimitiveSettings(primitive); break;
    case PrimitiveType::Domain:    addDomainPrimitiveSettings(primitive); break;
    }
}

// ============================================================================
// Настройки конкретных типов
// ============================================================================

void SettingsPanel::addSquarePrimitiveSettings(Primitive *primitive) {
    auto *sq = dynamic_cast<Square*>(primitive);
    if (!sq) return;
    clearGroupBox();
    addBackToDomainRow();

    addHeader("Квадрат", BuildAction::Geometry,
              "Построить геометрию", "icons/geometry/build.png");
    addNameRow(sq->getLabel(),
               [sq](const QString &v) { sq->setLabel(v); });
    addComboRow("Тип объекта", {"Заполненный", "Только границы"}, sq->getType(),
                [sq](const QString &v) { sq->setType(v); });
    addSpinRow("Длина стороны (м)", sq->getSideLength(), 0.000, 100000, 3,
               [sq](double v) { sq->setSideLength(v); });
    addComboRow("Точка для перемещения",
                {"В центре", "В левом верхнем углу"}, sq->getCenter(),
                [sq](const QString &v) { sq->setCenter(v); });
    addSpinRow("x (м)", sq->getX(), -100000, 100000, 3,
               [sq](double v) { sq->setX(v); });
    addSpinRow("y (м)", sq->getY(), -100000, 100000, 3,
               [sq](double v) { sq->setY(v); });
    addSpinRow("Вращение (градусы)", sq->getRotation(), -360, 360, 1,
               [sq](double v) { sq->setRotation(v); });
}

void SettingsPanel::addRectanglePrimitiveSettings(Primitive *primitive) {
    auto *r = dynamic_cast<Rectangle*>(primitive);
    if (!r) return;
    clearGroupBox();
    addBackToDomainRow();

    addHeader("Прямоугольник", BuildAction::Geometry,
              "Построить геометрию", "icons/geometry/build.png");
    addNameRow(r->getLabel(),
               [r](const QString &v) { r->setLabel(v); });
    addComboRow("Тип объекта", {"Заполненный", "Только границы"}, r->getType(),
                [r](const QString &v) { r->setType(v); });
    addSpinRow("Ширина (м)", r->getWidth(), 0.000, 100000, 3,
               [r](double v) { r->setWidth(v); });
    addSpinRow("Высота (м)", r->getHeight(), 0.000, 100000, 3,
               [r](double v) { r->setHeight(v); });
    addComboRow("Точка для перемещения",
                {"В центре", "В левом верхнем углу"}, r->getCenter(),
                [r](const QString &v) { r->setCenter(v); });
    addSpinRow("x (м)", r->getX(), -100000, 100000, 3,
               [r](double v) { r->setX(v); });
    addSpinRow("y (м)", r->getY(), -100000, 100000, 3,
               [r](double v) { r->setY(v); });
    addSpinRow("Вращение (градусы)", r->getRotation(), -360, 360, 1,
               [r](double v) { r->setRotation(v); });
}

void SettingsPanel::addCirclePrimitiveSettings(Primitive *primitive) {
    auto *c = dynamic_cast<Circle*>(primitive);
    if (!c) return;
    clearGroupBox();
    addBackToDomainRow();

    addHeader("Круг", BuildAction::Geometry,
              "Построить геометрию", "icons/geometry/build.png");
    addNameRow(c->getLabel(),
               [c](const QString &v) { c->setLabel(v); });
    addComboRow("Тип объекта", {"Заполненный", "Только границы"}, c->getType(),
                [c](const QString &v) { c->setType(v); });
    addSpinRow("Радиус (м)", c->getRadius(), 0.000, 100000, 3,
               [c](double v) { c->setRadius(v); });
    addSpinRow("Угол сектора (градусы)", c->getSectorAngle(), 0, 360, 1,
               [c](double v) { c->setSectorAngle(v); });
    addComboRow("Точка для перемещения",
                {"В центре", "В левом верхнем углу"}, c->getCenter(),
                [c](const QString &v) { c->setCenter(v); });
    addSpinRow("x (м)", c->getX(), -100000, 100000, 3,
               [c](double v) { c->setX(v); });
    addSpinRow("y (м)", c->getY(), -100000, 100000, 3,
               [c](double v) { c->setY(v); });
    addSpinRow("Вращение (градусы)", c->getRotation(), -360, 360, 1,
               [c](double v) { c->setRotation(v); });
}

void SettingsPanel::addLinePrimitiveSettings(Primitive *primitive) {
    auto *ln = dynamic_cast<Line*>(primitive);
    if (!ln) return;
    clearGroupBox();
    addBackToDomainRow();

    addHeader("Линия", BuildAction::Geometry,
              "Построить геометрию", "icons/geometry/build.png");
    addNameRow(ln->getLabel(),
               [ln](const QString &v) { ln->setLabel(v); });
    addSpinRow("Начальная точка X (м)", ln->getStartPointX(), -100000, 100000, 3,
               [ln](double v) { ln->setStartPointX(v); });
    addSpinRow("Начальная точка Y (м)", ln->getStartPointY(), -100000, 100000, 3,
               [ln](double v) { ln->setStartPointY(v); });
    addSpinRow("Конечная точка X (м)", ln->getEndPointX(), -100000, 100000, 3,
               [ln](double v) { ln->setEndPointX(v); });
    addSpinRow("Конечная точка Y (м)", ln->getEndPointY(), -100000, 100000, 3,
               [ln](double v) { ln->setEndPointY(v); });
}

void SettingsPanel::addPolygonPrimitiveSettings(Primitive *primitive) {
    auto *poly = dynamic_cast<Polygon*>(primitive);
    if (!poly) return;
    clearGroupBox();
    addBackToDomainRow();

    addHeader("Полигон", BuildAction::Geometry,
              "Построить геометрию", "icons/geometry/build.png");
    addNameRow(poly->getLabel(),
               [poly](const QString &v) { poly->setLabel(v); });

    addInfoRow("Координаты вершин:");

    QTableWidget *table = new QTableWidget(groupBox);
    table->setColumnCount(2);
    table->setHorizontalHeaderLabels({"x (м)", "y (м)"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setMinimumHeight(250);
    table->setSelectionBehavior(QAbstractItemView::SelectItems);

    QList<QPointF> vertices = poly->getVertices();
    int initialRows = qMax(1, vertices.size());
    table->setRowCount(initialRows);
    for (int i = 0; i < vertices.size(); ++i) {
        table->setItem(i, 0, new QTableWidgetItem(QString::number(vertices[i].x())));
        table->setItem(i, 1, new QTableWidgetItem(QString::number(vertices[i].y())));
    }
    for (int i = vertices.size(); i < initialRows; ++i) {
        table->setItem(i, 0, new QTableWidgetItem(""));
        table->setItem(i, 1, new QTableWidgetItem(""));
    }

    groupBoxLayout->addWidget(table, currentRow, 0, 1, 2);
    currentRow++;

    connect(table, &QTableWidget::cellChanged, this, [this, poly, table](int, int) {
        QList<QPointF> newVerts;
        for (int i = 0; i < table->rowCount(); ++i) {
            QTableWidgetItem *itemX = table->item(i, 0);
            QTableWidgetItem *itemY = table->item(i, 1);
            if (itemX && itemY && !itemX->text().trimmed().isEmpty()
                && !itemY->text().trimmed().isEmpty()) {
                bool okX, okY;
                double x = itemX->text().toDouble(&okX);
                double y = itemY->text().toDouble(&okY);
                if (okX && okY) newVerts.append(QPointF(x, y));
            }
        }
        poly->setVertices(newVerts);
        notifySourceChanged();
    });

    connect(table, &QTableWidget::cellChanged, this, [table](int, int) {
        if (table->rowCount() == 0) return;
        int lastRow = table->rowCount() - 1;
        QTableWidgetItem *x = table->item(lastRow, 0);
        QTableWidgetItem *y = table->item(lastRow, 1);
        if (x && y && !x->text().trimmed().isEmpty() && !y->text().trimmed().isEmpty()) {
            table->blockSignals(true);
            table->insertRow(table->rowCount());
            table->setItem(table->rowCount() - 1, 0, new QTableWidgetItem(""));
            table->setItem(table->rowCount() - 1, 1, new QTableWidgetItem(""));
            table->blockSignals(false);
        }
    });
}

void SettingsPanel::addDomainPrimitiveSettings(Primitive *primitive) {
    auto *dom = dynamic_cast<Domain*>(primitive);
    if (!dom) return;
    clearGroupBox();
    editingDomain = nullptr;

    addHeader("Расчётная область");
    addNameRow(dom->getLabel(),
               [dom](const QString &v) { dom->setLabel(v); });

    addInfoRow("Нажмите на примитив, чтобы отредактировать его параметры.\n"
               "Область перестроится автоматически.");

    // База
    if (Primitive *base = dom->getBasePrimitive()) {
        LosmocPushButton *btn = new LosmocPushButton("База: " + base->getLabel(), groupBox);
        groupBoxLayout->addWidget(btn, currentRow, 0, 1, 2);
        currentRow++;
        connect(btn, &QPushButton::clicked, this, [this, dom, base]() {
            editingDomain = dom;
            editSourcePrimitive(base);
        });
    }

    // Вычитаемые
    QList<Primitive*> subs = dom->getSubtractedPrimitives();
    for (int k = 0; k < subs.size(); ++k) {
        Primitive *sub = subs[k];
        if (!sub) continue;
        LosmocPushButton *btn = new LosmocPushButton(
            QString("Вычитание %1: %2").arg(k + 1).arg(sub->getLabel()), groupBox);
        groupBoxLayout->addWidget(btn, currentRow, 0, 1, 2);
        currentRow++;
        connect(btn, &QPushButton::clicked, this, [this, dom, sub]() {
            editingDomain = dom;
            editSourcePrimitive(sub);
        });
    }
}

// ============================================================================
// Редактирование исходных примитивов
// ============================================================================

void SettingsPanel::editSourcePrimitive(Primitive *primitive) {
    if (!primitive) return;
    switch (primitive->primitiveType()) {
    case PrimitiveType::Square:    addSquarePrimitiveSettings(primitive); break;
    case PrimitiveType::Rectangle: addRectanglePrimitiveSettings(primitive); break;
    case PrimitiveType::Circle:    addCirclePrimitiveSettings(primitive); break;
    case PrimitiveType::Line:      addLinePrimitiveSettings(primitive); break;
    case PrimitiveType::Polygon:   addPolygonPrimitiveSettings(primitive); break;
    default: break;
    }
}

void SettingsPanel::returnToDomainSettings() {
    if (!editingDomain) return;
    Domain *dom = editingDomain;
    editingDomain = nullptr;
    addDomainPrimitiveSettings(dom);
}

// ============================================================================
// Сетка и дефолт
// ============================================================================

void SettingsPanel::showMeshSettings(Mesh *mesh) {
    if (!mesh) return;
    editingDomain = nullptr;
    currentMesh = mesh;
    clearGroupBox();

    addHeader("Сетка (МКР)", BuildAction::Mesh, "Построить сетку");

    // Кнопка экспорта
    LosmocPushButton *exportBtn = new LosmocPushButton("Экспорт сетки", groupBox);
    exportBtn->setObjectName("buildButton");
    groupBoxLayout->addWidget(exportBtn, currentRow, 1);
    currentRow++;
    connect(exportBtn, &QPushButton::clicked, this, &SettingsPanel::exportMeshRequested);

    addSpinRow("Точек по X (nx)", mesh->getReqNx(), 2, 2000, 0,
               [mesh](double v) { mesh->setReqNx((int)std::lround(v)); });
    addSpinRow("Точек по Y (ny)", mesh->getReqNy(), 2, 2000, 0,
               [mesh](double v) { mesh->setReqNy((int)std::lround(v)); });
    addInfoRow("Шаг dx/dy вычисляется автоматически: "
               "ширина_области / (nx−1), высота / (ny−1).\n"
               "Минимум — 2 точки по каждой оси.\n"
               "Узлы внутри вырезанных отверстий будут исключены.");
}

void SettingsPanel::showDefaultSettings() {
    editingDomain = nullptr;
    currentMesh = nullptr;
    clearGroupBox();
    addInfoRow("Панель настроек", Qt::AlignCenter);
}

void SettingsPanel::clearSettings() {
    editingDomain = nullptr;
    currentMesh = nullptr;
    clearGroupBox();
    addInfoRow("Панель настроек", Qt::AlignCenter);
}