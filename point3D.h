#pragma once
#include "primitive3D.h"
class Point3D : public Primitive3D {
  public:
    Point3D(float x = 0, float y = 0, float z = 0) : Primitive3D(GL_POINTS), _position(x, y, z) {}
    Point3D(const Point3D &) = default;
    Point3D &operator=(const Point3D &) = default;
    float x() const { return _position.x(); }
    float y() const { return _position.y(); }
    float z() const { return _position.z(); }
    QVector3D position() const { return _position; }
    QVector4D color() const { return _color; }
    QVector3D normal() const { return _normal; }
    void setX(float v) { _position.setX(v); }
    void setY(float v) { _position.setY(v); }
    void setZ(float v) { _position.setZ(v); }
    using Primitive3D::setColor;
    void setColor(QVector4D v) override { _color = v; }
    void setNormal(const QVector3D &v);
    void init() override;
    QVector3D operator-(const Point3D &v) const { return _position - v._position; }
    QVector3D operator+(const Point3D &v) const { return _position + v._position; }
    Point3D operator+(const QVector3D &v) const;
    Point3D operator-(const QVector3D &v) const { return *this + (-v); }

  private:
    QVector3D _position;
    QVector4D _color{1, 1, 1, 1};
    QVector3D _normal{0, 1, 0};
};
