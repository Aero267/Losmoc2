#include "..\\header\\square.h"

Square::Square(QString name, QObject *parent): Primitive(name, parent){
    type = "Заполненный";
    sideLength = 0;
    center = "В центре";
    x = 0;
    y = 0;
    rotation = 0;
}

PrimitiveType Square::primitiveType() const { return PrimitiveType::Square; }

void Square::setType(QString t){type = t;}
void Square::setSideLength(double sl){sideLength = sl;}
void Square::setCenter(QString c){center = c;}
void Square::setX(double nx){x = nx;}
void Square::setY(double ny){y = ny;}
void Square::setRotation(double r){rotation = r;}

QString Square::getType(){return type;}
double Square::getSideLength(){return sideLength;}
QString Square::getCenter(){return center;}
double Square::getX(){return x;}
double Square::getY(){return y;}
double Square::getRotation(){return rotation;}

QPainterPath Square::getPath() const{
    QPainterPath path;
    double s = sideLength;
    if (s <= 0) return path;

    // Логика позиционирования (совпадает с тем, как мы рисуем в GraphicPanel)
    double sceneX, sceneY;
    if (center == "В центре") {
        sceneX = x - s / 2.0;
        sceneY = -y - s / 2.0;
    } else {
        sceneX = x;
        sceneY = -y - s;
    }

    path.addRect(sceneX, sceneY, s, s);

    // Учитываем вращение
    QTransform transform;
    transform.translate(sceneX + s/2.0, sceneY + s/2.0);
    transform.rotate(rotation);
    transform.translate(-(sceneX + s/2.0), -(sceneY + s/2.0));

    return transform.map(path);
}

