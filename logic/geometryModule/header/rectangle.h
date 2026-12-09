#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "..\\header\\primitive.h"

class Rectangle: public Primitive{
    Q_OBJECT
public:
    Rectangle(QString name, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;

    QString getType();
    double getWidth();
    double getHeight();
    QString getCenter();
    double getX();
    double getY();
    double getRotation();

    QPainterPath getPath() const override;

public slots:
    void setType(QString t);
    void setWidth(double w);
    void setHeight(double h);
    void setCenter(QString c);
    void setX(double nx);
    void setY(double ny);
    void setRotation(double r);
private:
    QString type;
    double width;
    double height;
    QString center;
    double x;
    double y;
    double rotation;
};

#endif // RECTANGLE_H
