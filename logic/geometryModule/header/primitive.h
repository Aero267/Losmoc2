#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include <QObject>
#include <QString>
#include <QPainterPath>

class Primitive: public QObject{

    Q_OBJECT
public:
    explicit Primitive(const QString &name, QObject *parent = nullptr): QObject(parent), label(name){}
    virtual ~Primitive() = default;

    virtual QString getClassType(){return QString("");}
    void setLabel(QString l){label=l;}
    QString getLabel(){return label;}

    virtual QPainterPath getPath() const { return QPainterPath(); }
protected:
    QString label;
};

#endif // PRIMITIVE_H
