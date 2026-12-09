#ifndef MESH_H
#define MESH_H

#include <QString>
#include <QList>

struct MeshNode {
    double x;
    double y;
    bool isActive;
};

class Mesh {
public:
    Mesh() = default;

    double getDx() const { return dx; }
    double getDy() const { return dy; }
    void setDx(double val) { dx = val; }
    void setDy(double val) { dy = val; }

    QList<MeshNode> getNodes() const { return nodes; }
    void setNodes(const QList<MeshNode> &newNodes) { nodes = newNodes; }
    void clearNodes() { nodes.clear(); }

private:
    double dx = 0.5;
    double dy = 0.5;
    QList<MeshNode> nodes;
};

#endif // MESH_H