#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include <QObject>
#include <QString>
#include <QPainterPath>

enum class PrimitiveType {
    Square,
    Rectangle,
    Circle,
    Polygon,
    Line,
    Domain
};

class Primitive : public QObject {
    Q_OBJECT
public:
    explicit Primitive(const QString &name, QObject *parent = nullptr)
        : QObject(parent), label(name) {}
    virtual ~Primitive() = default;

    // Тип примитива — обязательно реализуется в наследниках
    virtual PrimitiveType primitiveType() const = 0;

    // Человекочитаемое имя типа (для UI)
    static QString typeName(PrimitiveType t);
    QString displayName() const { return typeName(primitiveType()); }

    void setLabel(const QString &l) { label = l; }
    QString getLabel() const { return label; }

    virtual QPainterPath getPath() const { return QPainterPath(); }

protected:
    QString label;
};

#endif // PRIMITIVE_H