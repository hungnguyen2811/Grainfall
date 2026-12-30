#pragma once

#include "app/Input.h"
#include "sim/World.h"

#include <raylib.h>

#include <array>
#include <vector>

// Vẽ cả lưới bằng một texture: mỗi ô là một pixel, GPU phóng to lên kCellSize lần.
class Renderer {
public:
    // Phải tạo sau khi mở cửa sổ, vì texture nằm trên GPU.
    Renderer(int gridWidth, int gridHeight);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void drawWorld(const sim::World& world);
    void drawHud(const Controls& controls) const;

private:
    // palette_[vật liệu][tuổi thọ còn lại] là màu của ô, tính sẵn một lần.
    std::array<std::vector<Color>, sim::kMaterialCount> palette_;
    std::vector<Color> pixels_;
    Texture2D texture_;
};
