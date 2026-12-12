#include "..\\header\\primitive.h"

QString Primitive::typeName(PrimitiveType t) {
    switch (t) {
    case PrimitiveType::Square:    return "Квадрат";
    case PrimitiveType::Rectangle: return "Прямоугольник";
    case PrimitiveType::Circle:    return "Круг";
    case PrimitiveType::Line:      return "Линия";
    case PrimitiveType::Domain:    return "Область";
    case PrimitiveType::Polygon:   return "Полигон";
    }
    return QString();
}