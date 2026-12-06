#pragma once
#include "modules/Module.hpp"

class ScreenStretch : public Module {
public:
    ScreenStretch();

    void onInit() override;
    void onFrame() override;

    float stretchFactor = 1.35f;

    void loadConfig(const nlohmann::json& j) override;
    void saveConfig(nlohmann::json& j) override;

    static ScreenStretch* getInstance();
};
