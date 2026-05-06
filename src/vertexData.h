#ifndef CGPROJECT_VERTEXDATA_H
#define CGPROJECT_VERTEXDATA_H

#include <glm/glm.hpp>

struct VertexData {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 tangent;
    glm::vec2 uv;
};

#endif //CGPROJECT_VERTEXDATA_H