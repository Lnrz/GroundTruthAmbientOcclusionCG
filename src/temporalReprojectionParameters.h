#ifndef CGPROJECT_TEMPORALREPROJECTIONPARAMETERS_H
#define CGPROJECT_TEMPORALREPROJECTIONPARAMETERS_H

struct TemporalReprojectionParameters {
    uint32_t neighborHalfSize{ 2 };
    float depthThreshold{ .001f };
    float normalThreshold{ .9f };
    float learningRate{ .1f };
};

#endif //CGPROJECT_TEMPORALREPROJECTIONPARAMETERS_H