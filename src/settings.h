#ifndef CGPROJECT_SETTINGS_H
#define CGPROJECT_SETTINGS_H

#include "gtaoParameters.h"
#include "temporalReprojectionParameters.h"
#include "bilateralFilterParameters.h"

enum class RenderMode {
    Albedo = 0,
    AlbedoPlusAo = 1,
    Ao = 2,
    Normal =  3,
    Depth = 4,
    ViewPosition = 5
};

struct Settings {
    GtaoParameters gtaoParams{};
    TemporalReprojectionParameters reprojectionParams{};
    BilateralFilterParameters filterParams{};
    bool isReprojectionEnabled{ true };
    bool isFilterEnabled{ true };
    RenderMode mode{ RenderMode::Ao };
    bool isRestoreEnergyEnabled{ false };
};

#endif //CGPROJECT_SETTINGS_H