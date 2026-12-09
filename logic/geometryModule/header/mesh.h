#ifndef MESH_H
#define MESH_H

#include <QVector>
#include <cmath>

struct MeshNode {
    double x;
    double y;
    bool isActive;
};

class Mesh {
public:
    Mesh() = default;

    // ---- Параметры шага ----
    double getDx() const { return dx; }
    double getDy() const { return dy; }
    void setDx(double val) { dx = val; }
    void setDy(double val) { dy = val; }

    // ---- Размерность ----
    int getNx() const { return nx; }
    int getNy() const { return ny; }
    int nodeCount() const { return nx * ny; }
    bool isEmpty() const { return nx == 0 || ny == 0; }

    // ---- Начало сетки (в scene-координатах) ----
    double getX0() const { return x0; }
    double getY0() const { return y0; }

    // Создать пустую сетку nx×ny с началом в (x0, y0).
    // Все узлы получают координаты (x0 + i*dx, y0 + j*dy) и isActive=false.
    void resize(int nx_, int ny_, double x0_, double y0_);

    // ---- Доступ ----
    MeshNode* at(int i, int j) {
        if (i < 0 || i >= nx || j < 0 || j >= ny) return nullptr;
        return &nodes[i * ny + j];
    }
    const MeshNode* at(int i, int j) const {
        if (i < 0 || i >= nx || j < 0 || j >= ny) return nullptr;
        return &nodes[i * ny + j];
    }

    bool isActive(int i, int j) const {
        const MeshNode *n = at(i, j);
        return n && n->isActive;
    }

    double xAt(int i) const { return x0 + i * dx; }
    double yAt(int j) const { return y0 + j * dy; }

    // Прямой доступ к массиву (для решателя)
    const MeshNode* data() const { return nodes.constData(); }
    MeshNode*       data()       { return nodes.data(); }

    void clear() { nodes.clear(); nx = 0; ny = 0; x0 = 0; y0 = 0; }

private:
    double dx = 0.5;
    double dy = 0.5;
    double x0 = 0.0;
    double y0 = 0.0;
    int nx = 0;
    int ny = 0;
    QVector<MeshNode> nodes;
};

#endif // MESH_H