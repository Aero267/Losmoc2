#include "..\\header\\domain.h"

Domain::Domain(QString name, const QPainterPath &path, QObject *parent)
    : Primitive(name, parent), domainPath(path) {}

QString Domain::getClassType() { return "Область"; }

QPainterPath Domain::getPath() const { return domainPath; }