#include "app/Input.h"

#include "app/Config.h"

#include <raylib.h>

#include <algorithm>
#include <cmath>

namespace {

struct MaterialKey {
    int key;
    sim::Material material;
};

constexpr MaterialKey kMaterialKeys[] = {
    {KEY_ONE, sim::Material::Sand},
    {KEY_TWO, sim::Material::Water},
    {KEY_THREE, sim::Material::Stone},
    {KEY_FOUR, sim::Material::Wood},
    {KEY_FIVE, sim::Material::Fire},
    {KEY_SIX, sim::Material::Smoke},
};

GridPosition mouseGridPosition() {
    const Vector2 mouse = GetMousePosition();
    return {static_cast<int>(std::floor(mouse.x / config::kCellSize)),
            static_cast<int>(std::floor(mouse.y / config::kCellSize))};
}

void handleKeyboard(Controls& controls, sim::World& world) {
    for (const MaterialKey& entry : kMaterialKeys) {
        if (IsKeyPressed(entry.key)) {
            controls.material = entry.material;
        }
    }
    if (IsKeyPressed(KEY_SPACE)) {
        controls.paused = !controls.paused;
    }
    controls.stepOnce = IsKeyPressed(KEY_N) || IsKeyPressedRepeat(KEY_N);
    if (IsKeyPressed(KEY_C)) {
        world.clear();
    }
}

void handleMouse(Controls& controls, sim::World& world) {
    controls.brushRadius = std::clamp(controls.brushRadius + GetMouseWheelMove(),
                                      0.0f, config::kMaxBrushRadius);

    const bool painting = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const bool erasing = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    if (!painting && !erasing) {
        controls.lastBrushPosition.reset();
        return;
    }

    // Nối với vị trí ở khung hình trước để kéo chuột nhanh không bị đứt nét.
    const GridPosition current = mouseGridPosition();
    const GridPosition previous = controls.lastBrushPosition.value_or(current);
    world.paintLine(previous.x, previous.y, current.x, current.y,
                    controls.brushRadiusInCells(),
                    painting ? controls.material : sim::Material::Empty);
    controls.lastBrushPosition = current;
}

}  // namespace

void handleInput(Controls& controls, sim::World& world) {
    handleKeyboard(controls, world);
    handleMouse(controls, world);
}
