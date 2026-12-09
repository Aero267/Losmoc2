#include "..\\header\\mesh.h"

void Mesh::resize(int nx_, int ny_, double x0_, double y0_) {
    nx = nx_;
    ny = ny_;
    x0 = x0_;
    y0 = y0_;
    nodes.resize(nx * ny);
    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < ny; ++j) {
            MeshNode &n = nodes[i * ny + j];
            n.x = x0 + i * dx;
            n.y = y0 + j * dy;
            n.isActive = false;
        }
    }
}