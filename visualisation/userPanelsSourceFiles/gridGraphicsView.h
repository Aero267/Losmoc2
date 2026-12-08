#ifndef GRIDGRAPHICSVIEW_H
#define GRIDGRAPHICSVIEW_H

#include <QGraphicsView>

class GridGraphicsView : public QGraphicsView {
    Q_OBJECT
public:
    explicit GridGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;
};

#endif // GRIDGRAPHICSVIEW_H