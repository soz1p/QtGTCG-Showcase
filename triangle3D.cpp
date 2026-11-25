#include "triangle3D.h"
#include <cmath>
#include <stdexcept>
void Triangle3D::init() {
    clear();
    QVector3D n = QVector3D::crossProduct(_p1 - _p0, _p2 - _p0);
    if (!std::isfinite(n.lengthSquared()) || n.lengthSquared() < 1e-12f)
        throw std::invalid_argument("Degenerate or nonfinite triangle");
    _normal = n.normalized();
    for (const Point3D *p : {&_p0, &_p1, &_p2})
        append(p->position(), _color, _normal);
    _indices = {0, 1, 2};
}
