#pragma once

#include "sim/World.h"

#include <optional>

struct GridPosition {
    int x;
    int y;
};

// Trạng thái điều khiển của người chơi, giữ nguyên giữa các khung hình.
struct Controls {
    sim::Material material = sim::Material::Sand;
    float brushRadius = 4.0f;  // số thực để nhận được bước cuộn nhỏ của touchpad
    bool paused = false;
    bool stepOnce = false;  // chỉ true trong khung hình vừa bấm N

    // Vị trí cọ ở khung hình trước. Rỗng nếu chưa bấm chuột.
    std::optional<GridPosition> lastBrushPosition;

    int brushRadiusInCells() const { return static_cast<int>(brushRadius); }
    int brushSizeInCells() const { return 2 * brushRadiusInCells() + 1; }
};

// Đọc chuột và bàn phím, cập nhật controls và vẽ vào world.
void handleInput(Controls& controls, sim::World& world);
