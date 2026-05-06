#ifndef CGPROJECT_CAMERADATA_H
#define CGPROJECT_CAMERADATA_H

#include <glm/glm.hpp>

struct CameraData {
    float A, B;
    uint32_t width, height;
    glm::vec4 lowerLeftViewRay;
    glm::vec4 upperLeftViewRay;
    glm::vec4 lowerRightViewRay;
};

#endif //CGPROJECT_CAMERADATA_H