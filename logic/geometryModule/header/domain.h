#ifndef DOMAIN_H
#define DOMAIN_H

#include "..\\header\\primitive.h"
#include <QPainterPath>
#include <QPolygonF>
#include <QList>
#include <QPointF>

// Вершина (узел) на границе области
struct Vertex {
    QPointF pos;
};

// Ребро (сегмент), соединяющее две вершины по их индексам
struct Edge {
    int v1;
    int v2;
};

class Domain : public Primitive {
    Q_OBJECT
public:
    Domain(QString name, const QPainterPath &path, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;
    QPainterPath getPath() const override;

    QList<Vertex> getVertices() const { return vertices; }
    QList<Edge> getEdges() const { return edges; }

private:
    QPainterPath domainPath;
    QList<Vertex> vertices;
    QList<Edge> edges;

    void extractTopology(const QPainterPath &path);
};

#endif // DOMAIN_H