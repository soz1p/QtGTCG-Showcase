#pragma once
#include "point3D.h"
class LineSegment3D : public Primitive3D {
  public:
    LineSegment3D() : Primitive3D(GL_LINES) {}
    LineSegment3D(const Point3D &a, const Point3D &b) : Primitive3D(GL_LINES), _p0(a), _p1(b) {}
    Point3D p0() const { return _p0; }
    Point3D p1() const { return _p1; }
    QVector3D dir() const { return _p1 - _p0; }
    QVector4D color() const { return _color; }
    void setP0(const Point3D &p) { _p0 = p; }
    void setP1(const Point3D &p) { _p1 = p; }
    void setNormalP0(const QVector3D &n) { _normalP0 = n.normalized(); }
    void setNormalP1(const QVector3D &n) { _normalP1 = n.normalized(); }
    using Primitive3D::setColor;
    void setColor(QVector4D c) override { _color = c; }
    void init() override;

  private:
    Point3D _p0, _p1;
    QVector4D _color{1, 1, 1, 1};
    QVector3D _normalP0{0, 1, 0}, _normalP1{0, 1, 0};
};
