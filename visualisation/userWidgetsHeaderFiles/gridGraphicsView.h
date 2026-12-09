#ifndef GRIDGRAPHICSVIEW_H
#define GRIDGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QPoint>

class Mesh;

class GridGraphicsView : public QGraphicsView {
    Q_OBJECT
public:
    explicit GridGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);

    void setMesh(Mesh *mesh);   // <-- НОВОЕ

signals:
    void viewChanged();

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void drawForeground(QPainter *painter, const QRectF &rect) override;  // <-- НОВОЕ
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    bool panning = false;
    QPoint lastPanPos;
    Mesh *currentMesh = nullptr;   // <-- НОВОЕ
};

#endif // GRIDGRAPHICSVIEW_H