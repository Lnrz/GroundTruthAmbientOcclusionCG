#ifndef CGPROJECT_MENU_H
#define CGPROJECT_MENU_H

#include "settings.h"

struct MenuUpdates {
    bool isGtaoUpdated{ false };
    bool isReprojectionUpdated{ false };
    bool isFilterUpdated{ false };
    bool isRenderModeUpdated{ false };
    bool isRestoreEnergyUpdated{ false };
};

class Menu {
public:
    [[nodiscard]]
    MenuUpdates draw(Settings& settings);

    void render() const;

    [[nodiscard]]
    bool wantInput() const;

private:
    int renderMode{};
};

#endif //CGPROJECT_MENU_H