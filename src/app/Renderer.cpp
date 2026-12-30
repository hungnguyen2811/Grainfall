#include "app/Renderer.h"

#include "app/Config.h"
#include "app/MaterialStyle.h"

#include <algorithm>
#include <cstddef>

Renderer::Renderer(int gridWidth, int gridHeight)
    : pixels_(static_cast<std::size_t>(gridWidth) * static_cast<std::size_t>(gridHeight)) {
    for (std::size_t i = 0; i < palette_.size(); ++i) {
        const auto material = static_cast<sim::Material>(i);
        for (int life = 0; life <= sim::lifetimeOf(material).max; ++life) {
            palette_[i].push_back(colorOf(material, life));
        }
    }

    const Image image = GenImageColor(gridWidth, gridHeight, BLACK);
    texture_ = LoadTextureFromImage(image);
    UnloadImage(image);
}

Renderer::~Renderer() {
    UnloadTexture(texture_);
}

void Renderer::drawWorld(const sim::World& world) {
    std::ranges::transform(world.cells(), pixels_.begin(), [this](const sim::Cell& cell) {
        return palette_[static_cast<std::size_t>(cell.material)][cell.life];
    });
    UpdateTexture(texture_, pixels_.data());
    DrawTextureEx(texture_, {0.0f, 0.0f}, 0.0f, static_cast<float>(config::kCellSize), WHITE);
}

void Renderer::drawHud(const Controls& controls) const {
    const char* text = TextFormat("FPS: %d   Material: %s   Brush: %d%s", GetFPS(),
                                  styleOf(controls.material).name,
                                  controls.brushSizeInCells(),
                                  controls.paused ? "   PAUSED" : "");
    const int fontSize = 20;
    const int padding = 8;
    // Nền tối phía sau để chữ luôn đọc được khi cát phủ lên.
    DrawRectangle(0, 0, MeasureText(text, fontSize) + 2 * padding, fontSize + 2 * padding,
                  Fade(BLACK, 0.7f));
    DrawText(text, padding, padding, fontSize, RAYWHITE);
}
