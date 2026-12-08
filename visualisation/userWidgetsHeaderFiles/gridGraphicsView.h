#ifndef GRIDGRAPHICSVIEW_H
#define GRIDGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QPoint>

class GridGraphicsView : public QGraphicsView {
    Q_OBJECT
public:
    explicit GridGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);

signals:
    void viewChanged();   // пользователь зумил или панорамировал

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    bool panning = false;
    QPoint lastPanPos;
};

#endif // GRIDGRAPHICSVIEW_H