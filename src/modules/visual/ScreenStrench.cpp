#include "ScreenStretch.hpp"
#include <bedrocktools/memory/Signatures.hpp>
#include <bedrocktools/sdk/Memory.hpp>
#include <pl/memory/Hook.hpp>
#include <pl/Mod.hpp>

using RenderLevelFn = void(*)(void* _this, void* screenContext);
static RenderLevelFn originalRenderLevel = nullptr;
static pl::memory::HookHandle screenStretchHook;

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

    // === СЮДА ВСТАВЬ ЛОГИКУ РАСТЯЖЕНИЯ ===
    // Например, изменение матрицы проекции или вызов оригинальной функции
    // с модифицированными параметрами. Пока просто вызываем оригинал.
    originalRenderLevel(_this, screenContext);
}

void ScreenStretch::onInit() {
    // Здесь мы используем новый API HookHandle вместо старого hookFunc
    // Адрес функции (addr) ты должен получить из Signatures.hpp
    auto addr = pl::memory::resolveSignature("ScreenView_render", "libminecraftpe.so"); 
    
    if (addr == 0) {
        // Если адрес не найден, хук не ставим
        return;
    }

    screenStretchHook = pl::memory::HookHandle(
        reinterpret_cast<void*>(addr),
        reinterpret_cast<void*>(&hookedRenderLevel),
        reinterpret_cast<void**>(&originalRenderLevel),
        pl::memory::HookPriority::Normal
    );
}

void ScreenStretch::onFrame() {
    // Пусто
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