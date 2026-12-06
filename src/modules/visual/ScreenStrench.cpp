#include "ScreenStretch.hpp"
#include <bedrocktools/memory/Signatures.hpp>
#include <bedrocktools/sdk/Memory.hpp>
#include <pl/memory/Hook.hpp>
#include <pl/Mod.hpp>

using RenderLevelFn = void(*)(void* _this, void* screenContext);
static RenderLevelFn originalRenderLevel = nullptr;

ScreenStretch::ScreenStretch()
    : Module("ScreenStretch", "Растягивает 3D мир, не трогая UI") {
    masterEnabled = false;
    enabled = false;
}

ScreenStretch* ScreenStretch::getInstance() {
    static ScreenStretch instance;
    return &instance;
}

static void hookedRenderLevel(void* _this, void* screenContext) {
    auto* mod = ScreenStretch::getInstance();
    if (!mod || !mod->enabled || !originalRenderLevel) {
        if (originalRenderLevel) {
            originalRenderLevel(_this, screenContext);
        }
        return;
    }

    // Когда подставишь точное смещение матрицы проекции (OFFSET) под 26.52:
    // float* projMatrix = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(screenContext) + OFFSET);
    // float origX = projMatrix[0];
    // projMatrix[0] = origX * mod->stretchFactor;
    // originalRenderLevel(_this, screenContext);
    // projMatrix[0] = origX;

    originalRenderLevel(_this, screenContext);
}

void ScreenStretch::onInit() {
    uintptr_t addr = bedrocktools::memory::resolve(
        bedrocktools::memory::SignatureId::RenderLevel
    );

    if (addr == 0) {
        return;
    }

    // В Preloader hookFunc обычно принимает (target, detour, &original) или (target, detour):
    // Если компилятор ругнётся на сигнатуру pl::memory::hookFunc — пришли текст ошибки, подстроим под твой Preloader.
    pl::memory::hookFunc(
        reinterpret_cast<void*>(addr),
        reinterpret_cast<void*>(&hookedRenderLevel),
        reinterpret_cast<void**>(&originalRenderLevel)
    );
}

void ScreenStretch::onFrame() {
    // Логика работает в хуке рендера кадра
}

void ScreenStretch::loadConfig(const nlohmann::json& j) {
    Module::loadConfig(j);
    if (j.contains("stretchFactor") && j["stretchFactor"].is_number()) {
        stretchFactor = j["stretchFactor"].get<float>();
    }
}

void ScreenStretch::saveConfig(nlohmann::json& j) {
    Module::saveConfig(j);
    j["stretchFactor"] = stretchFactor;
}
