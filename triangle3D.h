#pragma once
#include "point3D.h"
class Triangle3D : public Primitive3D {
  public:
    Triangle3D() : Primitive3D(GL_TRIANGLES) {}
    Triangle3D(const Point3D &a, const Point3D &b, const Point3D &c)
        : Primitive3D(GL_TRIANGLES), _p0(a), _p1(b), _p2(c) {}
    Point3D p0() const { return _p0; }
    Point3D p1() const { return _p1; }
    Point3D p2() const { return _p2; }
    void setP0(const Point3D &p) { _p0 = p; }
    void setP1(const Point3D &p) { _p1 = p; }
    void setP2(const Point3D &p) { _p2 = p; }
    QVector3D normal() const { return _normal; }
    QVector4D color() const { return _color; }
    using Primitive3D::setColor;
    void setColor(QVector4D c) override { _color = c; }
    void init() override;

  private:
    Point3D _p0, _p1, _p2;
    QVector4D _color{1, 1, 1, 1};
    QVector3D _normal;
};
