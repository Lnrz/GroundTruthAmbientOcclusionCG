#ifndef CGPROJECT_GTAOPARAMETERS_H
#define CGPROJECT_GTAOPARAMETERS_H

#include <glm\glm.hpp>

struct GtaoParameters {
    uint32_t sliceNum{ 3 };
    uint32_t samplesPerSliceSide{ 3 };
    float nearFieldAoRadius{ .1 };
    float fallOffStartPerc{ .3 };
    glm::vec2 pixelSize{}; // on the image plane at Z=-1
    glm::vec2 radiusBounds{ 4, 128 }; // (min, max) in pixels
};

#endif //CGPROJECT_GTAOPARAMETERS_H
