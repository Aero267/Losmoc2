#ifndef LINE_H
#define LINE_H

#include "..\\header\\primitive.h"

class Line: public Primitive{
    Q_OBJECT
public:
    Line(QString name, QObject *parent = nullptr);

    PrimitiveType primitiveType() const override;

    QString getStartPointSpecify();
    double getStartPointX();
    double getStartPointY();
    QString getEndPointSpecify();
    double getEndPointX();
    double getEndPointY();

public slots:
    void setStartPointSpecify(QString sPs);
    void setStartPointX(double sPx);
    void setStartPointY(double sPy);
    void setEndPointSpecify(QString ePs);
    void setEndPointX(double ePx);
    void setEndPointY(double ePy);

private:
    QString startPointSpecify;
    double startPointX;
    double startPointY;
    QString endPointSpecify;
    double endPointX;
    double endPointY;
};

#endif // LINE_H
