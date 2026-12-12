#ifndef GRAPHICPANEL_H
#define GRAPHICPANEL_H

#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QList>
#include <QHash>
#include <QResizeEvent>
#include <QToolButton>

class Square;
class Rectangle;
class Circle;
class Line;
class Domain;
class GridGraphicsView;
class Mesh;
class Polygon;

class GraphicPanel : public QWidget {
    Q_OBJECT
public:
    explicit GraphicPanel(QWidget *parent = nullptr);

public slots:
    void buildAll(const QList<Primitive*> &primitives);
    void selectPrimitives(const QList<Primitive*> &primitives);
    void resetView(); // Сброс вида (кнопка)
    void showMesh(Mesh *mesh);

signals:
    void graphicsSelectionChanged(const QList<Primitive*> &selectedPrimitives);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onSceneSelectionChanged();

private:
    void setupUI();
    void buildSquare(Square *square);
    void buildRectangle(Rectangle *rectangle);
    void buildCircle(Circle *circle);
    void buildLine(Line *line);
    void buildDomain(Domain *domain);
    void fitViewToItems();
    void updateSelectionVisuals();
    void buildPolygon(Polygon *polygon);

    QGraphicsScene *scene;
    GridGraphicsView *view;
    QToolButton *resetBtn;
    QHash<QGraphicsItem*, Primitive*> itemMap;
    bool manualView = false; // Флаг: пользователь сам зумил/двигал
};

#endif // GRAPHICPANEL_H