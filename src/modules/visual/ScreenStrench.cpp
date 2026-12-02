#include "ScreenStretch.hpp"
#include <bedrocktools/memory/Signatures.hpp>
#include <bedrocktools/sdk/Memory.hpp>
#include <pl/memory/Hook.hpp> // Библиотека для создания хуков

ScreenStretch::ScreenStretch() 
    : Module("ScreenStretch", "Растягивает 3D мир, не трогая UI (как Ware Client)") {
    masterEnabled = false; 
    enabled = false;
}

ScreenStretch* ScreenStretch::getInstance() {
    static ScreenStretch instance;
    return &instance;
}

// Указатель на оригинальную функцию рендера
using RenderLevelFunc = void(*)(void* _this, void* screenContext, void* ...);
RenderLevelFunc originalRenderLevel = nullptr;

void ScreenStretch::onInit() {
    // Ищем адрес функции RenderLevel через их систему сигнатур
    uintptr_t addr = bedrocktools::memory::resolve(
        bedrocktools::memory::SignatureId::RenderLevel
    );
    
    if (addr != 0) {
        // Вешаем хук (в Preloader это обычно делается так)
        // pl::memory::hookFunc(addr, [](void* _this, void* screenContext) {
        //     if (!ScreenStretch::getInstance()->enabled) {
        //         originalRenderLevel(_this, screenContext);
        //         return;
        //     }
        //     
        //     // Здесь мы должны изменить матрицу в screenContext
        //     // Точное смещение матрицы мы пока не знаем, поэтому код закомментирован
        //     
        //     originalRenderLevel(_this, screenContext);
        // });
    }
}

void ScreenStretch::onFrame() {
    // Оставляем пустым, так как вся логика в хуке
}

void ScreenStretch::loadConfig(const nlohmann::json& j) {
    Module::loadConfig(j);
    if (j.contains("stretchFactor")) {
        stretchFactor = j["stretchFactor"].get<float>();
    }
}

void ScreenStretch::saveConfig(nlohmann::json& j) {
    Module::saveConfig(j);
    j["stretchFactor"] = stretchFactor;
}