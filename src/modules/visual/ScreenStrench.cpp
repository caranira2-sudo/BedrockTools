#include "ScreenStretch.hpp"
#include <iostream>

ScreenStretch::ScreenStretch() 
    : Module("ScreenStretch", "Растягивает 3D мир, не трогая UI (как Ware Client)") {
    // Инициализируем дефолтные значения
    masterEnabled = false; 
    enabled = false;
}

ScreenStretch* ScreenStretch::getInstance() {
    static ScreenStretch instance;
    return &instance;
}

void ScreenStretch::onFrame() {
    // Этот метод вызывается каждый кадр (или на каждом рендере)
    // ЗДЕСЬ ПОЗЖЕ БУДЕТ ЛОГИКА РАСТЯГА
    // Но пока мы просто оставим заглушку, чтобы код скомпилировался.
}

void ScreenStretch::loadConfig(const nlohmann::json& j) {
    Module::loadConfig(j); // Загружаем базовые настройки (вкл/выкл)
    
    if (j.contains("stretchFactor")) {
        stretchFactor = j["stretchFactor"].get<float>();
    }
}

void ScreenStretch::saveConfig(nlohmann::json& j) {
    Module::saveConfig(j); // Сохраняем базовые настройки
    
    j["stretchFactor"] = stretchFactor;
}