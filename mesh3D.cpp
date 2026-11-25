#include "mesh3D.h"
#include "cube.h"
#include "linesegment3D.h"
#include "triangle3D.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
namespace {
const QVector4D faceColors[6] = {{1, .15f, .12f, .4f}, {.15f, 1, .3f, .4f}, {.2f, .4f, 1, .4f},
                                 {1, .85f, .1f, .4f},  {.9f, .2f, 1, .4f},  {.1f, 1, 1, .4f}};
}
void Mesh3D::createGrid(int w, int h, int d) {
    const QVector3D ends[3] = {{float(w), 0, 0}, {0, float(h), 0}, {0, 0, float(d)}};
    const QVector4D colors[3] = {{.9f, .15f, .15f, 1}, {.1f, .7f, .2f, 1}, {.1f, .3f, 1, 1}};
    for (unsigned i = 0; i < 3; ++i) {
        auto line = std::make_unique<LineSegment3D>(Point3D(),
                                                    Point3D(ends[i].x(), ends[i].y(), ends[i].z()));
        line->setColor(colors[i]);
        line->init();
        _primitives3D.push_back(std::move(line));
    }
}
void Mesh3D::drawCubeWithTriangle(float size) {
    if (!std::isfinite(size) || size <= 0)
        throw std::invalid_argument("Invalid cube size");
    constexpr unsigned faces[6][4] = {{0, 1, 3, 2}, {4, 6, 7, 5}, {0, 4, 5, 1},
                                      {2, 3, 7, 6}, {1, 5, 7, 3}, {0, 2, 6, 4}};
    Point3D points[8];
    for (unsigned i = 0; i < 8; ++i)
        points[i] = Point3D(float(i % 2) * size, float(i / 4) * size, float((i / 2) % 2) * size);
    for (unsigned f = 0; f < 6; ++f) {
        for (const auto &t : {std::array<unsigned, 3>{faces[f][0], faces[f][1], faces[f][2]},
                              std::array<unsigned, 3>{faces[f][0], faces[f][2], faces[f][3]}}) {
            auto triangle = std::make_unique<Triangle3D>(points[t[0]], points[t[1]], points[t[2]]);
            triangle->setColor(faceColors[f]);
            triangle->init();
            _primitives3D.push_back(std::move(triangle));
        }
    }
}
void Mesh3D::drawCubeWithTriangle(const Point3D *origin, float size) {
    if (!origin)
        throw std::invalid_argument("Missing cube origin");
    _primitives3D.push_back(std::make_unique<Cube>(*origin, size, faceColors));
}
void Mesh3D::runTest() {
    _primitives3D.clear();
    createGrid(5, 5, 5);
    drawCubeWithTriangle(1);
    Point3D origin(3, 2, 2);
    drawCubeWithTriangle(&origin, 1);
    auto point = std::make_unique<Point3D>(1.8f, 1.5f, 1);
    point->setColor(.9f, .5f, .1f, 1);
    point->init();
    _primitives3D.push_back(std::move(point));
}
std::pair<QVector3D, float> Mesh3D::bounds() const {
    QVector3D lo(std::numeric_limits<float>::max(), std::numeric_limits<float>::max(),
                 std::numeric_limits<float>::max());
    QVector3D hi = -lo;
    bool any = false;
    for (const auto &primitive : _primitives3D) {
        const auto &v = primitive->vertices();
        for (size_t i = 0; i + VertexStride <= v.size(); i += VertexStride) {
            any = true;
            for (int axis = 0; axis < 3; ++axis) {
                lo[axis] = std::min(lo[axis], v[i + axis]);
                hi[axis] = std::max(hi[axis], v[i + axis]);
            }
        }
    }
    if (!any)
        return {QVector3D(), 1};
    return {(lo + hi) * .5f, std::max(1.0f, (hi - lo).length() * .5f)};
}
