#include "cube.h"
#include <cmath>
#include <stdexcept>
Cube::Cube() : Primitive3D(GL_TRIANGLES) {
    setColor(QVector4D(.6f, .7f, .9f, 1));
}
Cube::Cube(Point3D origin, float size, const QVector4D colors[6])
    : Primitive3D(GL_TRIANGLES), _origin(origin), _size(size) {
    setColor(colors);
    init();
}
void Cube::setColor(QVector4D c) {
    _colors.fill(c);
}
void Cube::setColor(const QVector4D colors[6]) {
    if (!colors)
        throw std::invalid_argument("Missing cube colors");
    for (size_t i = 0; i < 6; ++i)
        _colors[i] = colors[i];
}
void Cube::init() {
    clear();
    if (!std::isfinite(_size) || _size <= 0)
        throw std::invalid_argument("Cube size must be positive and finite");
    // Outward CCW winding: bottom, top, front, back, right, left.
    constexpr unsigned faces[6][4] = {{0, 1, 3, 2}, {4, 6, 7, 5}, {0, 4, 5, 1},
                                      {2, 3, 7, 6}, {1, 5, 7, 3}, {0, 2, 6, 4}};
    auto position = [&](unsigned i) {
        return _origin.position() +
               QVector3D(float(i % 2), float(i / 4), float((i / 2) % 2)) * _size;
    };
    for (unsigned f = 0; f < 6; ++f) {
        QVector3D a = position(faces[f][0]), b = position(faces[f][1]), c = position(faces[f][2]);
        QVector3D normal = QVector3D::crossProduct(b - a, c - a).normalized();
        unsigned base = static_cast<unsigned>(_vertices.size() / VertexStride);
        for (unsigned index : faces[f])
            append(position(index), _colors[f], normal);
        _indices.insert(_indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
    }
}
