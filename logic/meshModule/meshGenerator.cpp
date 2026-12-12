#include "meshGenerator.h"


#include <QPainterPath>
#include <cmath>

MeshGenerator::Result MeshGenerator::generate(Mesh &mesh,
                                               const QList<Primitive*> &primitives)
{
    Result r;

    // 1. Собираем расчётные области
    QList<Primitive*> domains;
    for (Primitive *p : primitives)
        if (p->primitiveType() == PrimitiveType::Domain) domains.append(p);

    if (domains.isEmpty()) {
        r.error = "Нет расчётных областей. Сначала создайте Область (Вычитание).";
        return r;
    }

    // 2. Общий bounding box
    QRectF bbox;
    for (Primitive *d : domains) {
        QPainterPath path = d->getPath();
        if (path.isEmpty()) continue;
        bbox = bbox.isNull() ? path.boundingRect()
                             : bbox.united(path.boundingRect());
    }
    if (bbox.isNull() || bbox.isEmpty()) {
        r.error = "Области пусты (нулевой размер).";
        return r;
    }

    // 3. Проверка шага и размерности
    const double dx = mesh.getDx();
    const double dy = mesh.getDy();
    if (dx <= 0 || dy <= 0) {
        r.error = "Шаг сетки dx/dy должен быть положительным.";
        return r;
    }

    const int nx = (int)std::ceil(bbox.width()  / dx) + 1;
    const int ny = (int)std::ceil(bbox.height() / dy) + 1;

    if ((qint64)nx * ny > 500000) {
        r.error = QString("Ожидается %1 узлов — больше 500 000.\n"
                          "Увеличьте шаг dx/dy или уменьшите область.")
                    .arg((qint64)nx * ny);
        return r;
    }

    // 4. Создаём сетку (левый-верхний угол bbox в scene-координатах)
    mesh.resize(nx, ny, bbox.left(), bbox.top());

    // 5. Заполняем флаг isActive
    // 6. Заполняем isActive
    int activeCount = 0, inactiveCount = 0;

    // Допуск на погрешность вычислений с плавающей точкой (1 мм)
    const double eps = 1e-3;

    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < ny; ++j) {
            MeshNode *n = mesh.at(i, j);
            if (!n) continue;

            bool active = false;
            for (Primitive *d : domains) {
                QPainterPath path = d->getPath();

                // Проверяем саму точку и 4 соседние микро-точки.
                // Если хотя бы одна внутри — узел активен.
                if (path.contains(QPointF(n->x, n->y)) ||
                    path.contains(QPointF(n->x - eps, n->y)) ||
                    path.contains(QPointF(n->x + eps, n->y)) ||
                    path.contains(QPointF(n->x, n->y - eps)) ||
                    path.contains(QPointF(n->x, n->y + eps)) ||
                    path.contains(QPointF(n->x - eps, n->y - eps)) ||
                    path.contains(QPointF(n->x + eps, n->y - eps)) ||
                    path.contains(QPointF(n->x - eps, n->y + eps)) ||
                    path.contains(QPointF(n->x + eps, n->y + eps))) {
                    active = true;
                    break;
                }
            }
            n->isActive = active;
            if (active) activeCount++; else inactiveCount++;
        }
    }

    r.ok = true;
    r.nx = nx;
    r.ny = ny;
    r.activeCount = activeCount;
    r.inactiveCount = inactiveCount;
    return r;
}