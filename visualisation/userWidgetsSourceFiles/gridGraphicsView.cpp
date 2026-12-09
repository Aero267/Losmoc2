#include "..\\userWidgetsHeaderFiles\\gridGraphicsView.h"
#include "..\\..\\logic\\geometryModule\\header\\mesh.h"

#include <QPainter>
#include <QPen>
#include <QFont>
#include <QFontMetrics>
#include <QPolygonF>
#include <cmath>

#include <QWheelEvent>
#include <QMouseEvent>
#include <QScrollBar>

GridGraphicsView::GridGraphicsView(QGraphicsScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent) {}

void GridGraphicsView::drawBackground(QPainter *painter, const QRectF &rect) {
    QGraphicsView::drawBackground(painter, rect);
    if (viewport()->width() <= 0 || rect.width() <= 0) return;

    double pixelsPerUnit = viewport()->width() / rect.width();
    if (pixelsPerUnit <= 0 || !std::isfinite(pixelsPerUnit)) return;

    // Круглый шаг сетки (~70 пикселей между линиями)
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

    painter->save();

    // ================== СЕТКА ==================
    QPen gridPen(QColor("#2a2a2a"));
    gridPen.setCosmetic(true);
    gridPen.setWidth(1);
    painter->setPen(gridPen);

    double xStart = std::floor(rect.left() / step) * step;
    for (double x = xStart; x <= rect.right(); x += step)
        painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));

    double yStart = std::floor(rect.top() / step) * step;
    for (double y = yStart; y <= rect.bottom(); y += step)
        painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));

    // ================== ОСИ (с фантомами) ==================
    const double edgeOffset = 14.0 / pixelsPerUnit; // отступ от края
    const double arrowSize  = 10.0 / pixelsPerUnit;

    QPen axisPen(QColor("#555555"));
    axisPen.setCosmetic(true);
    axisPen.setWidth(2);

    QPen proxyPen(QColor("#6a6a6a"));
    proxyPen.setCosmetic(true);
    proxyPen.setWidth(1);
    proxyPen.setStyle(Qt::DashLine);

    // ---- Горизонтальная ось X (sceneY = 0) ----
    double drawY;
    bool xAxisInView = (rect.top() <= 0 && 0 <= rect.bottom());
    bool xOriginAbove = false, xOriginBelow = false;
    if (xAxisInView) {
        drawY = 0;
        painter->setPen(axisPen);
        painter->drawLine(QPointF(rect.left(), 0), QPointF(rect.right(), 0));
    } else {
        xOriginAbove = (rect.top() > 0);
        drawY = xOriginAbove ? rect.top() + edgeOffset
                             : rect.bottom() - edgeOffset;

        painter->setPen(proxyPen);
        painter->drawLine(QPointF(rect.left(), drawY), QPointF(rect.right(), drawY));

        double cx = rect.center().x();
        QPolygonF arrow;
        if (xOriginAbove) {
            arrow << QPointF(cx, drawY - arrowSize)
                  << QPointF(cx - arrowSize * 0.6, drawY + arrowSize * 0.3)
                  << QPointF(cx + arrowSize * 0.6, drawY + arrowSize * 0.3);
        } else {
            arrow << QPointF(cx, drawY + arrowSize)
                  << QPointF(cx - arrowSize * 0.6, drawY - arrowSize * 0.3)
                  << QPointF(cx + arrowSize * 0.6, drawY - arrowSize * 0.3);
        }
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor("#6a6a6a"));
        painter->drawPolygon(arrow);
        painter->setBrush(Qt::NoBrush);
    }

    // ---- Вертикальная ось Y (sceneX = 0) ----
    double drawX;
    bool yAxisInView = (rect.left() <= 0 && 0 <= rect.right());
    bool yOriginLeft = false, yOriginRight = false;
    if (yAxisInView) {
        drawX = 0;
        painter->setPen(axisPen);
        painter->drawLine(QPointF(0, rect.top()), QPointF(0, rect.bottom()));
    } else {
        yOriginLeft = (rect.left() > 0);
        drawX = yOriginLeft ? rect.left() + edgeOffset
                            : rect.right() - edgeOffset;

        painter->setPen(proxyPen);
        painter->drawLine(QPointF(drawX, rect.top()), QPointF(drawX, rect.bottom()));

        double cy = rect.center().y();
        QPolygonF arrow;
        if (yOriginLeft) {
            arrow << QPointF(drawX - arrowSize, cy)
                  << QPointF(drawX + arrowSize * 0.3, cy - arrowSize * 0.6)
                  << QPointF(drawX + arrowSize * 0.3, cy + arrowSize * 0.6);
        } else {
            arrow << QPointF(drawX + arrowSize, cy)
                  << QPointF(drawX - arrowSize * 0.3, cy - arrowSize * 0.6)
                  << QPointF(drawX - arrowSize * 0.3, cy + arrowSize * 0.6);
        }
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor("#6a6a6a"));
        painter->drawPolygon(arrow);
        painter->setBrush(Qt::NoBrush);
    }

    painter->restore();

    // ================== ПОДПИСИ ==================
    // Рисуем в пиксельных координатах, чтобы цифры не масштабировались с зумом
    painter->save();
    painter->resetTransform();
    painter->setPen(QColor("#909090"));
    QFont font = painter->font();
    font.setPointSize(8);
    painter->setFont(font);

    QFontMetrics fm(font);

    // Куда рисовать подписи X, чтобы не обрезались об край
    double xLabelDY = 14.0;
    if (!xAxisInView && !xOriginAbove) xLabelDY = -4.0; // фантом снизу — подписи сверху

    for (double x = xStart; x <= rect.right(); x += step) {
        if (std::abs(x) < step * 0.01) continue;
        QPointF sp = mapFromScene(QPointF(x, drawY));
        QString label = QString::number(x, 'g', 3);
        int w = fm.horizontalAdvance(label);
        painter->drawText(QPointF(sp.x() - w / 2.0, sp.y() + xLabelDY), label);
    }

    // Куда рисовать подписи Y, чтобы не обрезались об край
    for (double sy = yStart; sy <= rect.bottom(); sy += step) {
        if (std::abs(sy) < step * 0.01) continue;
        QPointF sp = mapFromScene(QPointF(drawX, sy));
        QString label = QString::number(-sy, 'g', 3); // modelY = -sceneY
        int w = fm.horizontalAdvance(label);
        double dx = (yAxisInView || yOriginLeft) ? 4.0 : -(w + 4.0);
        painter->drawText(QPointF(sp.x() + dx, sp.y() + 4), label);
    }

    painter->restore();
}

void GridGraphicsView::wheelEvent(QWheelEvent *event) {
    if (event->angleDelta().y() == 0) return;

    const double factor = (event->angleDelta().y() > 0) ? 1.15 : (1.0 / 1.15);
    const double currentScale = transform().m11();
    const double newScale = currentScale * factor;

    // Защита от бесконечного зума
    if (newScale < 0.001 || newScale > 10000.0) {
        event->accept();
        return;
    }

    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    scale(factor, factor);
    emit viewChanged();
    event->accept();
}

void GridGraphicsView::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::MiddleButton) {
        panning = true;
        lastPanPos = event->pos();
        viewport()->setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void GridGraphicsView::mouseMoveEvent(QMouseEvent *event) {
    if (panning) {
        const QPoint delta = event->pos() - lastPanPos;
        lastPanPos = event->pos();
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        emit viewChanged();
        event->accept();
        return;
    }
    QGraphicsView::mouseMoveEvent(event);
}

void GridGraphicsView::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::MiddleButton && panning) {
        panning = false;
        viewport()->unsetCursor();
        event->accept();
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void GridGraphicsView::setMesh(Mesh *mesh) {
    currentMesh = mesh;
    viewport()->update();
}

void GridGraphicsView::drawForeground(QPainter *painter, const QRectF &rect) {
    if (!currentMesh || currentMesh->isEmpty()) return;

    painter->save();
    painter->resetTransform(); // рисуем в экранных пикселях

    const QBrush activeBrush(QColor("#4ec9b0"));   // бирюзовый — активный
    const QBrush inactiveBrush(QColor("#444444")); // тёмно-серый — вырезанный

    const int nx = currentMesh->getNx();
    const int ny = currentMesh->getNy();

    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < ny; ++j) {
            const MeshNode *n = currentMesh->at(i, j);
            if (!n) continue;

            const QPointF scenePt(n->x, n->y);
            if (!rect.contains(scenePt)) continue; // за кадром — пропускаем

            const QPointF sp = mapFromScene(scenePt);
            painter->fillRect(QRectF(sp.x() - 1.5, sp.y() - 1.5, 3.0, 3.0),
                              n->isActive ? activeBrush : inactiveBrush);
        }
    }

    painter->restore();
}