#ifndef MESHGENERATOR_H
#define MESHGENERATOR_H

#include <QString>
#include "..\\geometryModule\\header\\mesh.h"
#include "..\\geometryModule\\header\\primitive.h"

class MeshGenerator {
public:
    struct Result {
        bool ok = false;
        QString error;
        int nx = 0, ny = 0;
        int activeCount = 0, inactiveCount = 0;
    };

    // Генерирует mesh на основе активных Domain в списке primitives.
    // mesh (dx, dy) должен быть установлен заранее.
    static Result generate(Mesh &mesh, const QList<Primitive*> &primitives);
};

#endif