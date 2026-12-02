#pragma once
#include "modules/Module.hpp"

class ScreenStretch : public Module {
public:
    ScreenStretch();
    
    // Переопределяем метод кадра, чтобы обновлять матрицу
    void onFrame() override;
    
    // Наши настройки
    float stretchFactor = 1.35f;
    
    // Методы для сохранения силы растяга в конфиг
    void loadConfig(const nlohmann::json& j) override;
    void saveConfig(nlohmann::json& j) override;

    // Статический метод, чтобы движок мог быстро получить модуль
    static ScreenStretch* getInstance();
};