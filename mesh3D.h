#pragma once
#include "point3D.h"
#include "primitive3D.h"
#include <memory>
#include <utility>
class Mesh3D {
  public:
    const std::vector<std::unique_ptr<Primitive3D>> &primitives3D() const { return _primitives3D; }
    void createGrid(int w, int h, int d);
    void drawCubeWithTriangle(float size);
    void drawCubeWithTriangle(const Point3D *origin, float size);
    void runTest();
    std::pair<QVector3D, float> bounds() const;

  private:
    std::vector<std::unique_ptr<Primitive3D>> _primitives3D;
};
