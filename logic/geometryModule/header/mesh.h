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

    // ---- Шаг сетки (вычисляется при генерации) ----
    double getDx() const { return dx; }
    double getDy() const { return dy; }

    // ---- Количество точек, задаваемое пользователем ----
    int getReqNx() const { return reqNx; }
    int getReqNy() const { return reqNy; }
    void setReqNx(int val) { reqNx = val; }
    void setReqNy(int val) { reqNy = val; }

    // ---- Размерность фактической сетки ----
    int getNx() const { return nx; }
    int getNy() const { return ny; }
    int nodeCount() const { return nx * ny; }
    bool isEmpty() const { return nx == 0 || ny == 0; }

    // ---- Начало сетки (в scene-координатах) ----
    double getX0() const { return x0; }
    double getY0() const { return y0; }

    // Создать сетку nx×ny с началом (x0, y0) и шагом (dx, dy).
    void resize(int nx_, int ny_, double x0_, double y0_,
                double dx_, double dy_);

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

    const MeshNode* data() const { return nodes.constData(); }
    MeshNode*       data()       { return nodes.data(); }

    void clear() { nodes.clear(); nx = 0; ny = 0; x0 = 0; y0 = 0; }

private:
    int reqNx = 20;
    int reqNy = 20;

    double dx = 0.5;
    double dy = 0.5;
    double x0 = 0.0;
    double y0 = 0.0;
    int nx = 0;
    int ny = 0;
    QVector<MeshNode> nodes;
};

#endif // MESH_H