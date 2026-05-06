#ifndef CGPROJECT_MESH_H
#define CGPROJECT_MESH_H

#include "glad/glad.h"

struct Mesh {
    uint64_t indexByteOffset{};
    GLint vertexOffset{};
    uint32_t textureOffset{};
    GLsizei indexCount{};
};

#endif //CGPROJECT_MESH_H