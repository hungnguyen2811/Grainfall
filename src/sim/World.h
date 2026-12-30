#pragma once

#include "sim/Material.h"
#include "sim/Rng.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace sim {

// Một ô của lưới.
struct Cell {
    Material material = Material::Empty;
    bool moved = false;  // đã di chuyển trong bước hiện tại chưa
};

// Lưới hạt và luật mô phỏng. Gốc tọa độ (0, 0) ở góc trên bên trái,
// x tăng sang phải, y tăng xuống dưới.
class World {
public:
    // Số ô tối đa nước chảy ngang được trong một lần di chuyển.
    static constexpr int kWaterSpread = 5;

    World(int width, int height, std::uint32_t seed);

    int width() const { return width_; }
    int height() const { return height_; }
    bool contains(int x, int y) const;

    // Đọc và ghi một ô. Tọa độ phải nằm trong lưới.
    Material at(int x, int y) const;
    void set(int x, int y, Material material);

    // Toàn bộ ô theo từng hàng, từ trên xuống dưới. Chỉ để đọc.
    std::span<const Cell> cells() const { return cells_; }
    int count(Material material) const;

    // Vẽ hình tròn hoặc nét liền. Phần nằm ngoài lưới bị bỏ qua.
    void paintCircle(int centerX, int centerY, int radius, Material material);
    void paintLine(int x0, int y0, int x1, int y1, int radius, Material material);
    void clear();

    // Chạy mô phỏng đúng một bước.
    void step();

private:
    void updateCell(int x, int y);
    void updateSand(int x, int y);
    void updateWater(int x, int y);

    // Các hàm try... trả về true nếu hạt đã di chuyển.
    // side là -1 (trái) hoặc 1 (phải).

    // Đổi chỗ hạt với ô đích, nếu hạt đi vào ô đó được.
    bool tryMove(int fromX, int fromY, int toX, int toY);

    // Trượt chéo xuống. Ô bên cạnh cũng phải đi vào được, để cát không lọt qua
    // khe chéo của vách đá mỏng.
    bool trySlide(int x, int y, int side);

    // Chảy ngang tối đa kWaterSpread ô.
    bool tryFlow(int x, int y, int side);

    bool canEnter(Material mover, int x, int y) const;
    int randomSide();
    std::size_t indexOf(int x, int y) const;

    int width_;
    int height_;
    std::vector<Cell> cells_;
    Rng rng_;
};

}  // namespace sim
