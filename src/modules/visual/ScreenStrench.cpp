#include "ScreenStretch.hpp"
#include <bedrocktools/memory/Signatures.hpp>
#include <bedrocktools/sdk/Memory.hpp>
#include <pl/memory/Hook.hpp> // Подключаем хук из Preloader
#include <pl/Mod.hpp>

// Указатель на оригинальную функцию рендера
using RenderLevelFn = void(*)(void* _this, void* screenContext);
RenderLevelFn originalRenderLevel = nullptr;

ScreenStretch::ScreenStretch() 
    : Module("ScreenStretch", "Растягивает 3D мир, не трогая UI (как Ware Client)") {
    masterEnabled = false; 
    enabled = false;
}

ScreenStretch* ScreenStretch::getInstance() {
    static ScreenStretch instance;
    return &instance;
}

void ScreenStretch::onInit() {
    // 1. Находим адрес функции RenderLevel
    uintptr_t addr = bedrocktools::memory::resolve(
        bedrocktools::memory::SignatureId::RenderLevel
    );
    
    if (addr == 0) {
        // Если сигнатура не найдена (например, игра обновилась)
        return;
    }

    // 2. Создаем хук
    // В Preloader это обычно делается так (синтаксис может отличаться в зависимости от версии)
    /*
    pl::memory::hookFunc(addr, [](void* _this, void* screenContext) {
        if (!ScreenStretch::getInstance()->enabled) {
            originalRenderLevel(_this, screenContext);
            return;
        }

        // 3. ЗДЕСЬ МЫ МЕНЯЕМ МАТРИЦУ
        // Нам нужно найти, по какому смещению (offset) в screenContext лежит матрица проекции.
        // Пока мы этого не знаем, поэтому код ниже закомментирован.
        // 
        // float* projMatrix = (float*)((uintptr_t)screenContext + OFFSET);
        // float originalValue = projMatrix[0]; // Сохраняем оригинал
        // projMatrix[0] *= ScreenStretch::getInstance()->stretchFactor; // Растягиваем

        // 4. Вызываем оригинальный рендер (мир отрисуется растянутым)
        originalRenderLevel(_this, screenContext);

        // 5. Возвращаем матрицу обратно (чтобы UI не растянулся)
        // projMatrix[0] = originalValue;
    });
    */
}

void ScreenStretch::onFrame() {
    // Не используется, вся логика в хуке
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