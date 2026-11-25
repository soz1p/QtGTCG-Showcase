#pragma once
#include "point3D.h"
#include <array>
class Cube : public Primitive3D {
  public:
    Cube();
    Cube(Point3D origin, float size, const QVector4D colors[6]);
    Point3D origin() const { return _origin; }
    QVector4D color(int face) const { return _colors.at(static_cast<size_t>(face)); }
    using Primitive3D::setColor;
    void setColor(QVector4D c) override;
    void setColor(int face, QVector4D c) { _colors.at(static_cast<size_t>(face)) = c; }
    void setColor(const QVector4D colors[6]);
    void init() override;

  private:
    Point3D _origin;
    float _size = 1;
    std::array<QVector4D, 6> _colors;
};
