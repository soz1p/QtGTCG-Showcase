#pragma once
#include "mesh3D.h"
struct RenderCommand {
    GLenum type;
    unsigned first, count;
    QVector3D center;
    bool transparent;
};
struct RenderBatch {
    std::vector<float> vertices;
    std::vector<unsigned> indices;
    std::vector<RenderCommand> commands;
    static RenderBatch build(const Mesh3D &scene);
};
