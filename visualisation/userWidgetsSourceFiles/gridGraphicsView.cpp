#include "..\\userWidgetsHeaderFiles\\gridGraphicsView.h"

#include <QPainter>
#include <QPen>
#include <QFont>
#include <cmath>

GridGraphicsView::GridGraphicsView(QGraphicsScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent) {}

void GridGraphicsView::drawBackground(QPainter *painter, const QRectF &rect) {
    QGraphicsView::drawBackground(painter, rect);

    if (viewport()->width() <= 0 || rect.width() <= 0) return;

    double pixelsPerUnit = viewport()->width() / rect.width();

    // Подбираем «круглый» шаг сетки так, чтобы линии шли через ~70 пикселей
    double targetPx = 70.0;
    double rawStep = targetPx / pixelsPerUnit;
    if (rawStep <= 0 || !std::isfinite(rawStep)) return;

    double magnitude = std::pow(10.0, std::floor(std::log10(rawStep)));
    double norm = rawStep / magnitude;
    double niceFactor;
    if      (norm < 1.5) niceFactor = 1.0;
    else if (norm < 3.5) niceFactor = 2.0;
    else if (norm < 7.5) niceFactor = 5.0;
    else                 niceFactor = 10.0;
    double step = niceFactor * magnitude;

    // --- Сетка ---
    QPen gridPen(QColor("#2a2a2a"));
    gridPen.setCosmetic(true);
    gridPen.setWidth(1);
    painter->setPen(gridPen);

    double left = std::floor(rect.left() / step) * step;
    for (double x = left; x <= rect.right(); x += step) {
        painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
    }
    double top = std::floor(rect.top() / step) * step;
    for (double y = top; y <= rect.bottom(); y += step) {
        painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
    }

    // --- Оси X и Y ---
    QPen axisPen(QColor("#555555"));
    axisPen.setCosmetic(true);
    axisPen.setWidth(2);
    painter->setPen(axisPen);

    if (rect.left() <= 0 && 0 <= rect.right()) {
        painter->drawLine(QPointF(0, rect.top()), QPointF(0, rect.bottom()));
    }
    if (rect.top() <= 0 && 0 <= rect.bottom()) {
        painter->drawLine(QPointF(rect.left(), 0), QPointF(rect.right(), 0));
    }

    // --- Подписи ---
    // Переключаемся в экранные координаты, чтобы цифры не масштабировались вместе со сценой
    painter->save();
    painter->resetTransform();
    painter->setPen(QColor("#909090"));
    QFont font = painter->font();
    font.setPointSize(8);
    painter->setFont(font);

    // Подписи по X (вдоль оси X)
    if (rect.top() <= 0 && 0 <= rect.bottom()) {
        for (double x = left; x <= rect.right(); x += step) {
            if (std::abs(x) < step * 0.01) continue; // не подписываем сам ноль
            QPointF sp = mapFromScene(QPointF(x, 0));
            painter->drawText(QPointF(sp.x() - 10, sp.y() + 14),
                              QString::number(x, 'g', 3));
        }
    }
    // Подписи по Y (вдоль оси Y)
    if (rect.left() <= 0 && 0 <= rect.right()) {
        for (double y = top; y <= rect.bottom(); y += step) {
            if (std::abs(y) < step * 0.01) continue;
            QPointF sp = mapFromScene(QPointF(0, y));
            painter->drawText(QPointF(sp.x() + 4, sp.y() + 4),
                              QString::number(y, 'g', 3));
        }
    }
    painter->restore();
}