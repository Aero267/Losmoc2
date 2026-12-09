#ifndef CIRCLE_H
#define CIRCLE_H

#include "..\\header\\primitive.h"

class Circle: public Primitive{
    Q_OBJECT
public:
    Circle(QString name, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;

    QString getType();
    double getRadius();
    double getSectorAngle();
    QString getCenter();
    double getX();
    double getY();
    double getRotation();

    QPainterPath getPath() const override;

public slots:
    void setType(QString t);
    void setRadius(double r);
    void setSectorAngle(double sa);
    void setCenter(QString c);
    void setX(double nx);
    void setY(double ny);
    void setRotation(double r);
private:
    QString type;
    double radius;
    double sectorAngle;
    QString center;
    double x;
    double y;
    double rotation;
};

#endif // CIRCLE_H
