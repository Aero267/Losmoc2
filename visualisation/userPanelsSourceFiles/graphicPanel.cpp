#include "..\\userPanelsHeaderFiles\\graphicPanel.h"
#include "..\\userWidgetsHeaderFiles\\gridGraphicsView.h"
#include "..\\..\\logic\\geometryModule\\header\\square.h"
#include "..\\..\\logic\\geometryModule\\header\\rectangle.h"
#include "..\\..\\logic\\geometryModule\\header\\circle.h"
#include "..\\..\\logic\\geometryModule\\header\\line.h"
#include "..\\..\\logic\\geometryModule\\header\\domain.h"

#include <QVBoxLayout>
#include <QGraphicsRectItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsLineItem>
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QDebug>
#include <QGridLayout>
#include <QToolButton>
#include <QStyle>

// --- Палитра фигур ---
static const QColor kDefaultFill   = QColor("#c8c8c8"); // светло-серый
static const QColor kDefaultStroke = QColor("#505050"); // тёмный контур на светлом
static const QColor kOutlineOnly   = QColor("#c8c8c8"); // контур «только границы» на тёмном фоне
static const QColor kSelectedFill  = QColor("#7fb8e6"); // светло-синий
static const QColor kSelectedStroke= QColor("#2d6ca3"); // тёмно-синий контур

GraphicPanel::GraphicPanel(QWidget *parent) : QWidget(parent) {
    setupUI();
}

void GraphicPanel::setupUI() {
    scene = new QGraphicsScene(this);

    view = new GridGraphicsView(scene);
    view->setRenderHint(QPainter::Antialiasing);
    view->setBackgroundBrush(QColor("#1e1e1e"));
    view->setAlignment(Qt::AlignCenter);
    view->setDragMode(QGraphicsView::NoDrag);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // --- Кнопка сброса вида ---
    QToolButton *resetBtn = new QToolButton(this);

    // Загружаем вашу иконку. Если её нет — используем стандартную.
    QIcon customIcon("icons/zoom_extents.png"); // <-- Укажите точное имя вашего файла
    if (customIcon.isNull()) {
        customIcon = style()->standardIcon(QStyle::SP_BrowserReload);
        qDebug() << "Внимание: иконка icons/fit.png не найдена. Используется стандартная.";
    }

    resetBtn->setIcon(customIcon);
    resetBtn->setIconSize(QSize(24, 24)); // Размер иконки
    resetBtn->setFixedSize(34, 34);       // Размер самой кнопки
    resetBtn->setToolTip("Показать всё (Сброс вида)");
    resetBtn->setCursor(Qt::PointingHandCursor);

    // Стилизуем кнопку под тёмную тему, чтобы она выделялась
    resetBtn->setStyleSheet(
        "QToolButton {"
        "  background-color: #2d2d30;"
        "  border: 1px solid #555555;"
        "  border-radius: 4px;"
        "}"
        "QToolButton:hover {"
        "  background-color: #3e3e42;"
        "  border-color: #777777;"
        "}"
        "QToolButton:pressed {"
        "  background-color: #1e1e1e;"
        "}"
    );
    connect(resetBtn, &QToolButton::clicked, this, &GraphicPanel::resetView);

    // --- Компоновка ---
    QGridLayout *layout = new QGridLayout(this);
    // Отступы: слева/снизу 0, справа/сверху 10 (чтобы кнопка не прилипала к краям)
    layout->setContentsMargins(0, 10, 10, 0);

    layout->addWidget(view, 0, 0);
    // Кладем кнопку в тот же угол, выравниваем по правому верхнему краю
    layout->addWidget(resetBtn, 0, 0, Qt::AlignTop | Qt::AlignRight);

    connect(scene, &QGraphicsScene::selectionChanged, this, &GraphicPanel::onSceneSelectionChanged);
    connect(view, &GridGraphicsView::viewChanged, this, [this]() { manualView = true; });
}

void GraphicPanel::buildAll(const QList<Primitive*> &primitives) {
    QList<Primitive*> previouslySelected;
    for (QGraphicsItem *item : scene->selectedItems())
        if (itemMap.contains(item)) previouslySelected.append(itemMap[item]);

    scene->blockSignals(true);
    scene->clear();
    itemMap.clear();

    for (Primitive *p : primitives) {
        if (!p) continue;
        const QString type = p->getClassType();
        if      (type == "Квадрат")        buildSquare(dynamic_cast<Square*>(p));
        else if (type == "Прямоугольник")  buildRectangle(dynamic_cast<Rectangle*>(p));
        else if (type == "Круг")           buildCircle(dynamic_cast<Circle*>(p));
        else if (type == "Линия")          buildLine(dynamic_cast<Line*>(p));
        else if (type == "Область")        buildDomain(dynamic_cast<Domain*>(p));
        else qDebug() << "GraphicPanel: тип не поддержан:" << type;
    }

    scene->blockSignals(false);

    manualView = false; // При сборке всегда сбрасываем зум
    selectPrimitives(previouslySelected);
    fitViewToItems();
}

void GraphicPanel::fitViewToItems() {
    if (scene->items().isEmpty()) { view->resetTransform(); return; }

    QRectF bbox = scene->itemsBoundingRect();
    if (bbox.width()  < 0.01) bbox.setWidth(1.0);
    if (bbox.height() < 0.01) bbox.setHeight(1.0);

    double margin = qMax(bbox.width(), bbox.height()) * 0.1;
    if (margin < 0.5) margin = 0.5;
    bbox.adjust(-margin, -margin, margin, margin);

    view->fitInView(bbox, Qt::KeepAspectRatio);
}

void GraphicPanel::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    if (!manualView) fitViewToItems();
}

void GraphicPanel::resetView() {
    manualView = false;
    fitViewToItems();
}

// ------------------------------------------------ ВЫДЕЛЕНИЕ

void GraphicPanel::onSceneSelectionChanged() {
    updateSelectionVisuals();

    QList<Primitive*> selected;
    for (QGraphicsItem *item : scene->selectedItems())
        if (itemMap.contains(item)) selected.append(itemMap[item]);
    emit graphicsSelectionChanged(selected);
}

void GraphicPanel::selectPrimitives(const QList<Primitive*> &primitives) {
    scene->blockSignals(true);
    scene->clearSelection();
    for (auto it = itemMap.begin(); it != itemMap.end(); ++it)
        if (primitives.contains(it.value())) it.key()->setSelected(true);
    scene->blockSignals(false);

    updateSelectionVisuals();
}

void GraphicPanel::updateSelectionVisuals() {
    for (auto it = itemMap.begin(); it != itemMap.end(); ++it) {
        QGraphicsItem *item = it.key();
        Primitive    *prim = it.value();
        bool selected = item->isSelected();

        // Линия
        if (auto *ln = dynamic_cast<QGraphicsLineItem*>(item)) {
            QPen pen = ln->pen();
            pen.setColor(selected ? kSelectedFill : kOutlineOnly);
            pen.setWidth(selected ? 3 : 2);
            pen.setCosmetic(true);
            ln->setPen(pen);
            continue;
        }

        // Все «заливочные» фигуры (в т.ч. Domain)
        if (auto *shape = dynamic_cast<QAbstractGraphicsShapeItem*>(item)) {
            QPen pen = shape->pen();
            pen.setWidth(selected ? 2 : 1);
            pen.setCosmetic(true);

            if (prim->getClassType() == "Область") {
                pen.setColor(selected ? kSelectedStroke : kDefaultStroke);
                shape->setPen(pen);
                QColor c = selected ? kSelectedFill : kDefaultFill;
                c.setAlpha(selected ? 180 : 140);
                shape->setBrush(c);
            } else {
                bool wasFilled = item->data(0).toBool();
                if (wasFilled) {
                    pen.setColor(selected ? kSelectedStroke : kDefaultStroke);
                    shape->setPen(pen);
                    shape->setBrush(selected ? kSelectedFill : kDefaultFill);
                } else {
                    pen.setColor(selected ? kSelectedFill : kOutlineOnly);
                    shape->setPen(pen);
                    shape->setBrush(Qt::NoBrush);
                }
            }
        }
    }
}

// ------------------------------------------------ КВАДРАТ

void GraphicPanel::buildSquare(Square *square) {
    if (!square) return;
    const double s = square->getSideLength();
    if (s <= 0) return;

    const double x = square->getX();
    const double y = square->getY();
    double sx, sy;
    if (square->getCenter() == "В центре") { sx = x - s/2.0; sy = -y - s/2.0; }
    else                                    { sx = x;         sy = -y - s;     }

    QGraphicsRectItem *item = new QGraphicsRectItem(0, 0, s, s);
    bool filled = (square->getType() != "Только границы");
    item->setData(0, filled);
    item->setPos(sx, sy);
    item->setTransformOriginPoint(s / 2.0, s / 2.0);
    item->setRotation(square->getRotation());
    item->setFlag(QGraphicsItem::ItemIsSelectable);
    scene->addItem(item);
    itemMap.insert(item, square);
}

// ------------------------------------------------ ПРЯМОУГОЛЬНИК

void GraphicPanel::buildRectangle(Rectangle *r) {
    if (!r) return;
    const double w = r->getWidth(), h = r->getHeight();
    if (w <= 0 || h <= 0) return;

    const double x = r->getX();
    const double y = r->getY();
    double sx, sy;
    if (r->getCenter() == "В центре") { sx = x - w/2.0; sy = -y - h/2.0; }
    else                              { sx = x;         sy = -y - h;     }

    QGraphicsRectItem *item = new QGraphicsRectItem(0, 0, w, h);
    bool filled = (r->getType() != "Только границы");
    item->setData(0, filled);
    item->setPos(sx, sy);
    item->setTransformOriginPoint(w / 2.0, h / 2.0);
    item->setRotation(r->getRotation());
    item->setFlag(QGraphicsItem::ItemIsSelectable);
    scene->addItem(item);
    itemMap.insert(item, r);
}

// ------------------------------------------------ КРУГ

void GraphicPanel::buildCircle(Circle *circle) {
    if (!circle) return;
    const double rad = circle->getRadius();
    if (rad <= 0) return;

    const double x = circle->getX();
    const double y = circle->getY();
    double cx, cy;
    if (circle->getCenter() == "В центре") { cx = x;         cy = -y;         }
    else                                    { cx = x + rad;   cy = -y - rad;   }

    const double sector = circle->getSectorAngle();
    const double rot    = circle->getRotation();
    const bool full = (sector <= 0.0 || sector >= 360.0);

    QAbstractGraphicsShapeItem *item = nullptr;
    if (full) {
        QGraphicsEllipseItem *ell = new QGraphicsEllipseItem(-rad, -rad, 2*rad, 2*rad);
        ell->setRotation(rot);
        item = ell;
    } else {
        QPainterPath path;
        path.moveTo(0, 0);
        path.arcTo(QRectF(-rad, -rad, 2*rad, 2*rad), rot, sector);
        path.closeSubpath();
        item = new QGraphicsPathItem(path);
    }

    bool filled = (circle->getType() != "Только границы");
    item->setData(0, filled);
    item->setPos(cx, cy);
    item->setFlag(QGraphicsItem::ItemIsSelectable);
    scene->addItem(item);
    itemMap.insert(item, circle);
}

// ------------------------------------------------ ЛИНИЯ

void GraphicPanel::buildLine(Line *line) {
    if (!line) return;
    const double x1 = line->getStartPointX();
    const double y1 = line->getStartPointY();
    const double x2 = line->getEndPointX();
    const double y2 = line->getEndPointY();
    if (qFuzzyCompare(x1, x2) && qFuzzyCompare(y1, y2)) return;

    QGraphicsLineItem *item = new QGraphicsLineItem(x1, -y1, x2, -y2);
    QPen pen(kOutlineOnly);
    pen.setCosmetic(true);
    pen.setWidth(2);
    item->setPen(pen);
    item->setFlag(QGraphicsItem::ItemIsSelectable);
    scene->addItem(item);
    itemMap.insert(item, line);
}

// ------------------------------------------------ ОБЛАСТЬ

void GraphicPanel::buildDomain(Domain *domain) {
    if (!domain) return;
    QPainterPath path = domain->getPath();
    if (path.isEmpty()) return;

    QGraphicsPathItem *item = new QGraphicsPathItem(path);
    item->setData(0, false); // не используем этот флаг для Domain
    item->setFlag(QGraphicsItem::ItemIsSelectable);
    scene->addItem(item);
    itemMap.insert(item, domain);
}