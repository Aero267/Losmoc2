#include "..\\header\\mesh.h"

void Mesh::resize(int nx_, int ny_, double x0_, double y0_,
                  double dx_, double dy_) {
    nx = nx_;
    ny = ny_;
    x0 = x0_;
    y0 = y0_;
    dx = dx_;
    dy = dy_;
    nodes.resize(nx * ny);
    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < ny; ++j) {
            MeshNode &n = nodes[i * ny + j];
            // Ячеечная схема: узлы в центрах ячеек, на полшага внутрь от границ
            n.x = x0 + (i + 0.5) * dx;
            n.y = y0 + (j + 0.5) * dy;
            n.isActive = false;
        }
    }
}