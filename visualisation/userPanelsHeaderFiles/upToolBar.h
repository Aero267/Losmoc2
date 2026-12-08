#ifndef UPTOOLBAR_H
#define UPTOOLBAR_H

#include <QToolBar>
#include <QAction>

class UpToolBar: public QToolBar{

    Q_OBJECT
public:
    UpToolBar(QWidget *parent = nullptr);
signals:
    //geometry
    void squareToolBarActionTriggered(const QString &text, const QIcon &icon);
    void rectangleToolBarActionTriggered(const QString &text, const QIcon &icon);
    void circleToolBarActionTriggered(const QString &text, const QIcon &icon);
    void lineToolBarActionTriggered(const QString &text, const QIcon &icon);
    void polygonToolBarActionTriggered(const QString &text, const QIcon &icon);
    void importToolBarActionTriggered(const QString &text, const QIcon &icon);
    void subtractToolBarActionTriggered();
public slots:
    //geometry
    void onSquareToolBarActionClicked();
    void onRectangleToolBarActionClicked();
    void onCircleToolBarActionClicked();
    void onLineToolBarActionClicked();
    void onPolygonToolBarActionClicked();
    void onImportToolBarActionClicked();

    void addGeometryActions();
    void addMaterialActions();
    void addPhysicsActions();
    void addMeshActions();
    void addStudyActions();
    void addResultsActions();
private:
    //geometry
    QAction *squareToolBarAction;
    QAction *rectangleToolBarAction;
    QAction *circleToolBarAction;
    QAction *lineToolBarAction;
    QAction *polygonToolBarAction;
    QAction *importToolBarAction;
    QAction *subtractToolBarAction;

    QPixmap *squareIcon = new QPixmap("icons\\geometry\\square.png");
    QPixmap *rectangleIcon = new QPixmap("icons\\geometry\\rectangle.png");
    QPixmap *circleIcon = new QPixmap("icons\\geometry\\circle.png");
    QPixmap *lineIcon = new QPixmap("icons\\geometry\\line.png");
    QPixmap *polygonIcon = new QPixmap("icons\\geometry\\polygon.png");
    QPixmap *importIcon = new QPixmap("icons\\geometry\\import.png");
    QPixmap *substractIcon = new QPixmap("icons\\geometry\\substract.png");

    void setupUI();
};

#endif // UPTOOLBAR_H
