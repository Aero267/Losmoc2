#include "..\\header\\line.h"

Line::Line(QString name, QObject *parent): Primitive(name, parent){
    startPointSpecify = "Координаты";
    startPointX = 0;
    startPointY = 0;
    endPointSpecify = "Координаты";
    endPointX = 0;
    endPointY = 0;
}

PrimitiveType Line::primitiveType() const { return PrimitiveType::Line; }

void Line::setStartPointSpecify(QString sPs){startPointSpecify = sPs;}
void Line::setStartPointX(double sPx){startPointX = sPx;}
void Line::setStartPointY(double sPy){startPointY = sPy;}
void Line::setEndPointSpecify(QString ePs){endPointSpecify = ePs;}
void Line::setEndPointX(double ePx){endPointX = ePx;}
void Line::setEndPointY(double ePy){endPointY = ePy;}

QString Line::getStartPointSpecify(){return startPointSpecify;}
double Line::getStartPointX(){return startPointX;}
double Line::getStartPointY(){return startPointY;}
QString Line::getEndPointSpecify(){return endPointSpecify;}
double Line::getEndPointX(){return endPointX;}
double Line::getEndPointY(){return endPointY;}

