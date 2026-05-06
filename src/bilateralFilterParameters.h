#ifndef CGPROJECT_BILATERALFILTERPARAMETERS_H
#define CGPROJECT_BILATERALFILTERPARAMETERS_H

struct BilateralFilterParameters {
    uint32_t filterHalfSize{ 2 };
    float pixelSigma{ 1.2f };
    float depthSigma{ .025f };
};

#endif //CGPROJECT_BILATERALFILTERPARAMETERS_H
