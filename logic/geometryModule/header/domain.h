#ifndef DOMAIN_H
#define DOMAIN_H

#include "..\\header\\primitive.h"
#include <QPainterPath>
#include <QPolygonF>
#include <QList>
#include <QPointF>

struct Vertex { QPointF pos; };
struct Edge { int v1; int v2; };

class Domain : public Primitive {
    Q_OBJECT
public:
    Domain(QString name, const QPainterPath &path, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;
    QPainterPath getPath() const override;

    QList<Vertex> getVertices() const { return vertices; }
    QList<Edge> getEdges() const { return edges; }

    // --- Исходные примитивы (для редактирования) ---
    void setSourcePrimitives(Primitive *base, const QList<Primitive*> &subs);
    Primitive* getBasePrimitive() const { return basePrimitive; }
    QList<Primitive*> getSubtractedPrimitives() const { return subtractedPrimitives; }

    // Пересчитывает domainPath по текущим параметрам исходных примитивов
    void rebuildPath();

private:
    QPainterPath domainPath;
    QList<Vertex> vertices;
    QList<Edge> edges;

    Primitive *basePrimitive = nullptr;
    QList<Primitive*> subtractedPrimitives;

    void extractTopology(const QPainterPath &path);
};

#endif