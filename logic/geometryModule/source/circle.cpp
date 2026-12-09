#include "..\\header\\circle.h"

Circle::Circle(QString name, QObject *parent): Primitive(name, parent){
    type = "Заполненный";
    radius = 0;
    sectorAngle = 0;
    center = "В центре";
    x = 0;
    y = 0;
    rotation = 0;
}

PrimitiveType Circle::primitiveType() const { return PrimitiveType::Circle; }

void Circle::setType(QString t){type = t;}
void Circle::setRadius(double r){radius = r;}
void Circle::setSectorAngle(double sa){sectorAngle = sa;}
void Circle::setCenter(QString c){center = c;}
void Circle::setX(double nx){x = nx;}
void Circle::setY(double ny){y = ny;}
void Circle::setRotation(double r){rotation = r;}

QString Circle::getType(){return type;}
double Circle::getRadius(){return radius;}
double Circle::getSectorAngle(){return sectorAngle;}
QString Circle::getCenter(){return center;}
double Circle::getX(){return x;}
double Circle::getY(){return y;}
double Circle::getRotation(){return rotation;}

QPainterPath Circle::getPath() const {
    QPainterPath path;
    if (radius <= 0) return path;

    double cx, cy;
    if (center == "В центре") {
        cx = x;
        cy = -y;
    } else {
        cx = x + radius;
        cy = -y - radius;
    }

    double sector = sectorAngle;
    if (sector <= 0 || sector >= 360) {
        path.addEllipse(QPointF(cx, cy), radius, radius);
    } else {
        // Сектор
        path.moveTo(cx, cy);
        path.arcTo(QRectF(cx - radius, cy - radius, 2 * radius, 2 * radius), rotation, sector);
        path.closeSubpath();
    }

    return path;
}

