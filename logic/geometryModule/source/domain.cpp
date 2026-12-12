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

    // --- ХАК: Повышаем детализацию ---
    // Увеличиваем путь в 1000 раз, чтобы Qt сгенерировал много точек
    QTransform scaleUp;
    scaleUp.scale(1000.0, 1000.0);
    QList<QPolygonF> contours = scaleUp.map(path).toSubpathPolygons();

    // Матрица для возврата координат обратно
    QTransform scaleDown;
    scaleDown.scale(0.001, 0.001);

    for (QPolygonF poly : contours) {
        if (poly.size() < 2) continue;

        // Возвращаем координаты обратно к нормальным размерам
        poly = scaleDown.map(poly);

        int firstIndexInContour = -1;
        int prevIndex = -1;

        for (const QPointF &pt : poly) {
            int currentIndex = -1;
            for (int i = 0; i < vertices.size(); ++i) {
                if (qAbs(vertices[i].pos.x() - pt.x()) < 1e-6 &&
                    qAbs(vertices[i].pos.y() - pt.y()) < 1e-6) {
                    currentIndex = i;
                    break;
                }
            }

            if (currentIndex == -1) {
                vertices.append({pt});
                currentIndex = vertices.size() - 1;
            }

            if (firstIndexInContour == -1) {
                firstIndexInContour = currentIndex;
            }

            if (prevIndex != -1 && prevIndex != currentIndex) {
                edges.append({prevIndex, currentIndex});
            }
            prevIndex = currentIndex;
        }

        if (prevIndex != -1 && firstIndexInContour != -1 && prevIndex != firstIndexInContour) {
            edges.append({prevIndex, firstIndexInContour});
        }
    }

    qDebug() << "Domain" << label << "extracted:" << vertices.size() << "vertices," << edges.size() << "edges.";
}