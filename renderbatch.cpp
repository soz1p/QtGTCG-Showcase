#include "renderbatch.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
RenderBatch RenderBatch::build(const Mesh3D &scene) {
    RenderBatch batch;
    for (const auto &primitive : scene.primitives3D()) {
        const auto &v = primitive->vertices();
        const auto &idx = primitive->indices();
        if (v.size() % VertexStride != 0 ||
            !std::all_of(v.begin(), v.end(), [](float f) { return std::isfinite(f); }))
            throw std::invalid_argument("Invalid vertex data");
        unsigned base = static_cast<unsigned>(batch.vertices.size() / VertexStride);
        unsigned group =
            primitive->type() == GL_TRIANGLES ? 3 : (primitive->type() == GL_LINES ? 2 : 1);
        if (idx.size() % group != 0)
            throw std::invalid_argument("Incomplete primitive indices");
        for (size_t i = 0; i < idx.size(); i += group) {
            RenderCommand command{primitive->type(), static_cast<unsigned>(batch.indices.size()),
                                  group, QVector3D(), false};
            for (unsigned j = 0; j < group; ++j) {
                unsigned index = idx[i + j];
                if (index >= v.size() / VertexStride)
                    throw std::invalid_argument("Index outside vertex buffer");
                size_t o = index * VertexStride;
                command.center += QVector3D(v[o], v[o + 1], v[o + 2]);
                command.transparent = command.transparent || v[o + 6] < .999f;
                batch.indices.push_back(base + index);
            }
            command.center /= float(group);
            batch.commands.push_back(command);
        }
        batch.vertices.insert(batch.vertices.end(), v.begin(), v.end());
    }
    return batch;
}
