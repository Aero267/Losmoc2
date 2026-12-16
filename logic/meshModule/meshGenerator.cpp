#include "meshGenerator.h"
#include "..\\geometryModule\\header\\domain.h"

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

    // 3. Проверка количества точек
    const int nx = mesh.getReqNx();
    const int ny = mesh.getReqNy();
    if (nx < 2 || ny < 2) {
        r.error = "Количество точек по каждой оси должно быть не меньше 2.";
        return r;
    }

    if ((qint64)nx * ny > 500000) {
        r.error = QString("Ожидается %1 узлов — больше 500 000.\n"
                          "Уменьшите количество точек по X или Y.")
                    .arg((qint64)nx * ny);
        return r;
    }

    // 4. Шаг вычисляется из размеров области и количества ячеек
    //    (ячеечная схема: nx ячеек, dx = ширина / nx)
    const double dx = bbox.width()  / nx;
    const double dy = bbox.height() / ny;
    if (dx <= 0 || dy <= 0) {
        r.error = "Область имеет нулевой размер по X или Y.";
        return r;
    }

    // 5. Создаём сетку (левый-верхний угол bbox в scene-координатах)
    mesh.resize(nx, ny, bbox.left(), bbox.top(), dx, dy);

    // 6. Заполняем isActive (с допуском на границах)
    int activeCount = 0, inactiveCount = 0;
    const double eps = 1e-3;

    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < ny; ++j) {
            MeshNode *n = mesh.at(i, j);
            if (!n) continue;

            bool active = false;
            for (Primitive *d : domains) {
                QPainterPath path = d->getPath();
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