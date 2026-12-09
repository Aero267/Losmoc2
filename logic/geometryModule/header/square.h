#ifndef SQUARE_H
#define SQUARE_H

#include "..\\header\\primitive.h"

class Square: public Primitive{
    Q_OBJECT
public:
    Square(QString name, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;

    QString getType();
    double getSideLength();
    QString getCenter();
    double getX();
    double getY();
    double getRotation();

    QPainterPath getPath() const override;

public slots:
    void setType(QString t);
    void setSideLength(double sl);
    void setCenter(QString c);
    void setX(double nx);
    void setY(double ny);
    void setRotation(double r);
private:
    QString type;
    double sideLength;
    QString center;
    double x;
    double y;
    double rotation;
};

#endif //SQUARE_H