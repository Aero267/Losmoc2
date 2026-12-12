#ifndef POLYGON_H
#define POLYGON_H

#include "..\\header\\primitive.h"
#include <QList>
#include <QPointF>

class Polygon : public Primitive {
    Q_OBJECT
public:
    Polygon(QString name, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;
    QPainterPath getPath() const override;

    QList<QPointF> getVertices() const { return vertices; }
    void setVertices(const QList<QPointF> &newVertices) { vertices = newVertices; }

private:
    QList<QPointF> vertices;
};

#endif // POLYGON_H