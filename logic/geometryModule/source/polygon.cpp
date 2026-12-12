#include "..\\header\\polygon.h"

Polygon::Polygon(QString name, QObject *parent) : Primitive(name, parent) {
    // Дефолтный треугольник, чтобы фигура сразу появилась на экране
}

PrimitiveType Polygon::primitiveType() const { return PrimitiveType::Polygon; }

QPainterPath Polygon::getPath() const {
    QPainterPath path;
    if (vertices.size() < 3) return path;

    // Первая точка
    path.moveTo(vertices[0].x(), -vertices[0].y());
    // Остальные точки
    for (int i = 1; i < vertices.size(); ++i) {
        path.lineTo(vertices[i].x(), -vertices[i].y());
    }
    path.closeSubpath(); // Замыкаем контур

    return path;
}