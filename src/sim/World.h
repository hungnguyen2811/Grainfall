#pragma once

#include "sim/ActivityMap.h"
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
    bool updated = false;    // đã di chuyển hoặc biến đổi trong bước hiện tại chưa
    std::uint16_t life = 0;  // số bước còn lại, chỉ dùng cho lửa và khói
};

// Lưới hạt và luật mô phỏng. Gốc tọa độ (0, 0) ở góc trên bên trái,
// x tăng sang phải, y tăng xuống dưới.
class World {
public:
    // Số ô tối đa nước chảy ngang được trong một lần di chuyển.
    static constexpr int kWaterSpread = 5;

    // Mỗi bước, một ô lửa đốt cháy mỗi ô gỗ kề bên với xác suất 1/kIgniteOneIn.
    static constexpr int kIgniteOneIn = 12;

    // Mỗi bước, một ô khói bay lên với xác suất 1/kSmokeRiseOneIn.
    static constexpr int kSmokeRiseOneIn = 3;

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
    void clearUpdatedFlags();
    void updateRow(int y, bool leftToRight);
    void updateCell(int x, int y);
    void updateSand(int x, int y);
    void updateWater(int x, int y);
    void updateFire(int x, int y);
    void updateSmoke(int x, int y);

    // Các hàm try... trả về true nếu hạt đã di chuyển.
    // side là -1 (trái) hoặc 1 (phải).

    // Đổi chỗ hạt với ô đích, nếu hạt đi vào ô đó được.
    bool tryMove(int fromX, int fromY, int toX, int toY);

    // Rơi thẳng xuống. Cũng trả về true nếu hạt chỉ cần chờ bước sau để rơi tiếp.
    bool tryFall(int x, int y);

    // Trượt chéo. vertical là 1 (xuống) hoặc -1 (lên). Ô bên cạnh cũng phải đi vào
    // được, để hạt không lọt qua khe chéo của vách đá mỏng.
    bool canSlide(int x, int y, int side, int vertical) const;
    bool trySlide(int x, int y, int side, int vertical);

    // Chảy ngang tối đa kWaterSpread ô.
    bool tryFlow(int x, int y, int side);

    bool isMaterial(int x, int y, Material material) const;
    bool canEnter(Material mover, int x, int y) const;
    // Tạo ô mới với tuổi thọ ngẫu nhiên, nếu vật liệu có tuổi thọ.
    Cell makeCell(Material material);

    // Biến ô thành vật liệu khác, tính là đã cập nhật trong bước này.
    void transform(int x, int y, Material material);

    // Giảm tuổi thọ đi một bước. Trả về false nếu hạt hết tuổi và đã biến mất.
    bool survivesAging(int x, int y);

    int randomSide();

    // Chọn một bên trong các bên đi được. Trả về 0 nếu cả hai đều không được.
    int chooseSide(bool canGoLeft, bool canGoRight);
    std::size_t indexOf(int x, int y) const;

    int width_;
    int height_;
    std::vector<Cell> cells_;
    ActivityMap activity_;
    Rng rng_;
};

}  // namespace sim
