#include "point3D.h"
#include <cmath>
#include <stdexcept>
void Point3D::setNormal(const QVector3D &v) {
    if (v.isNull() || !std::isfinite(v.x()) || !std::isfinite(v.y()) || !std::isfinite(v.z()))
        throw std::invalid_argument("Point normal must be finite and nonzero");
    _normal = v.normalized();
}
void Point3D::init() {
    clear();
    append(_position, _color, _normal);
    _indices = {0};
}
Point3D Point3D::operator+(const QVector3D &v) const {
    Point3D result(*this);
    result._position += v;
    result.init();
    return result;
}
