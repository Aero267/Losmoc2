#include "..\\header\\rectangle.h"

Rectangle::Rectangle(QString name, QObject *parent): Primitive(name, parent){
    type = "Заполненный";
    width = 0;
    height = 0;
    center = "В центре";
    x = 0;
    y = 0;
    rotation = 0;
}

PrimitiveType Rectangle::primitiveType() const { return PrimitiveType::Rectangle; }

void Rectangle::setType(QString t){type = t;}
void Rectangle::setWidth(double w){width = w;}
void Rectangle::setHeight(double h){height = h;}
void Rectangle::setCenter(QString c){center = c;}
void Rectangle::setX(double nx){x = nx;}
void Rectangle::setY(double ny){y = ny;}
void Rectangle::setRotation(double r){rotation = r;}

QString Rectangle::getType(){return type;}
double Rectangle::getWidth(){return width;}
double Rectangle::getHeight(){return height;}
QString Rectangle::getCenter(){return center;}
double Rectangle::getX(){return x;}
double Rectangle::getY(){return y;}
double Rectangle::getRotation(){return rotation;}

QPainterPath Rectangle::getPath() const {
    QPainterPath path;
    if (width <= 0 || height <= 0) return path;

    double sceneX, sceneY;
    if (center == "В центре") {
        sceneX = x - width / 2.0;
        sceneY = -y - height / 2.0;
    } else {
        sceneX = x;
        sceneY = -y - height;
    }

    path.addRect(sceneX, sceneY, width, height);

    QTransform transform;
    transform.translate(sceneX + width/2.0, sceneY + height/2.0);
    transform.rotate(rotation);
    transform.translate(-(sceneX + width/2.0), -(sceneY + height/2.0));

    return transform.map(path);
}

