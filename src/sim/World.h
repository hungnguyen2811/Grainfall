#pragma once

#include "sim/Material.h"
#include "sim/Rng.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace sim {

// Lưới hạt và luật mô phỏng. Gốc tọa độ (0, 0) ở góc trên bên trái,
// x tăng sang phải, y tăng xuống dưới.
class World {
public:
    World(int width, int height, std::uint32_t seed);

    int width() const { return width_; }
    int height() const { return height_; }
    bool contains(int x, int y) const;

    // Đọc và ghi một ô. Tọa độ phải nằm trong lưới.
    Material at(int x, int y) const;
    void set(int x, int y, Material material);

    // Toàn bộ ô theo từng hàng, từ trên xuống dưới. Chỉ để đọc.
    std::span<const Material> cells() const { return cells_; }
    int count(Material material) const;

    // Vẽ hình tròn hoặc nét liền. Phần nằm ngoài lưới bị bỏ qua.
    void paintCircle(int centerX, int centerY, int radius, Material material);
    void paintLine(int x0, int y0, int x1, int y1, int radius, Material material);
    void clear();

    // Chạy mô phỏng đúng một bước.
    void step();

private:
    void updateSand(int x, int y);

    bool isEmpty(int x, int y) const;

    // Đổi chỗ hạt với ô đích nếu ô đích trống. Trả về true nếu đã di chuyển.
    bool tryMove(int fromX, int fromY, int toX, int toY);

    // Trượt chéo xuống. side là -1 (trái) hoặc 1 (phải). Ô bên cạnh cũng phải
    // trống, để cát không lọt qua khe chéo của vách đá mỏng.
    bool trySlide(int x, int y, int side);

    std::size_t indexOf(int x, int y) const;

    int width_;
    int height_;
    std::vector<Material> cells_;
    Rng rng_;
};

}  // namespace sim
