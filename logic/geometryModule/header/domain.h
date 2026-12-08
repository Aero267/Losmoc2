#ifndef DOMAIN_H
#define DOMAIN_H

#include "..\\header\\primitive.h"
#include <QPainterPath>

class Domain : public Primitive {
    Q_OBJECT
public:
    Domain(QString name, const QPainterPath &path, QObject *parent = nullptr);

    QString getClassType() override;
    QPainterPath getPath() const override;

private:
    QPainterPath domainPath;
};

#endif // DOMAIN_H