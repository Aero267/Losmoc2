#include "..\\header\\domain.h"
#include <QDebug>

Domain::Domain(QString name, const QPainterPath &path, QObject *parent)
    : Primitive(name, parent), domainPath(path)
{
    extractTopology(path);
}

PrimitiveType Domain::primitiveType() const { return PrimitiveType::Domain; }
QPainterPath Domain::getPath() const { return domainPath; }

void Domain::extractTopology(const QPainterPath &path) {
    vertices.clear();
    edges.clear();

    // toSubpathPolygons() разбивает путь на независимые замкнутые контуры
    // (для "прямоугольник минус круг" их будет два: внешний контур и контур отверстия)
    QList<QPolygonF> contours = path.toSubpathPolygons();

    for (const QPolygonF &poly : contours) {
        if (poly.size() < 2) continue;

        int firstIndexInContour = -1;
        int prevIndex = -1;

        for (const QPointF &pt : poly) {
            // Ищем, есть ли уже такая вершина в общем списке
            int currentIndex = -1;
            for (int i = 0; i < vertices.size(); ++i) {
                // qFuzzyCompare может глючить на нулях, используем модуль разности
                if (qAbs(vertices[i].pos.x() - pt.x()) < 1e-6 &&
                    qAbs(vertices[i].pos.y() - pt.y()) < 1e-6) {
                    currentIndex = i;
                    break;
                }
            }

            // Если вершины нет — добавляем новую
            if (currentIndex == -1) {
                vertices.append({pt});
                currentIndex = vertices.size() - 1;
            }

            if (firstIndexInContour == -1) {
                firstIndexInContour = currentIndex;
            }

            // Соединяем с предыдущей вершиной
            if (prevIndex != -1 && prevIndex != currentIndex) {
                edges.append({prevIndex, currentIndex});
            }
            prevIndex = currentIndex;
        }

        // Замыкаем контур (последнее ребро к первой вершине)
        if (prevIndex != -1 && firstIndexInContour != -1 && prevIndex != firstIndexInContour) {
            edges.append({prevIndex, firstIndexInContour});
        }
    }

    qDebug() << "Domain" << label << "extracted:" << vertices.size() << "vertices," << edges.size() << "edges.";
}