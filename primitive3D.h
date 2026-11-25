#pragma once
#include <QVector3D>
#include <QVector4D>
#include <QtGui/qopengl.h>
#include <vector>
inline constexpr unsigned VertexStride = 10;
class Primitive3D {
  public:
    virtual ~Primitive3D() = default;
    virtual void init() = 0;
    virtual void setColor(QVector4D color) = 0;
    void setColor(float r, float g, float b, float a) { setColor(QVector4D(r, g, b, a)); }
    const std::vector<float> &vertices() const { return _vertices; }
    const std::vector<unsigned> &indices() const { return _indices; }
    GLenum type() const { return _type; }

  protected:
    explicit Primitive3D(GLenum type) : _type(type) {}
    void clear() {
        _vertices.clear();
        _indices.clear();
    }
    void append(QVector3D p, QVector4D c, QVector3D n) {
        _vertices.insert(_vertices.end(),
                         {p.x(), p.y(), p.z(), c.x(), c.y(), c.z(), c.w(), n.x(), n.y(), n.z()});
    }
    std::vector<float> _vertices;
    std::vector<unsigned> _indices;

  private:
    GLenum _type;
};
