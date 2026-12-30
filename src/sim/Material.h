#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace sim {

// Mỗi ô của lưới chứa đúng một vật liệu.
// Dùng std::uint8_t để mỗi ô chỉ tốn 1 byte.
enum class Material : std::uint8_t {
    Empty,
    Sand,
    Water,
    Stone,
    Wood,
    Fire,
    Smoke,
};

// Số vật liệu trong enum trên. Nhớ sửa khi thêm vật liệu mới.
inline constexpr int kMaterialCount = 7;

// Tuổi thọ của một hạt, tính bằng số bước, chọn ngẫu nhiên trong đoạn [min, max].
struct Lifetime {
    int min;
    int max;
};

// Lửa và khói tự biến mất khi hết tuổi thọ. Vật liệu khác tồn tại mãi: {0, 0}.
constexpr Lifetime lifetimeOf(Material material) {
    switch (material) {
        case Material::Fire:  return {60, 150};
        case Material::Smoke: return {180, 420};
        default:              return {0, 0};
    }
}

// Hạt nặng đẩy được hạt nhẹ hơn bằng cách đổi chỗ. Vật liệu đứng yên có khối lượng
// rất lớn nên không gì đẩy được. Bảng xếp theo đúng thứ tự của enum Material.
inline constexpr std::array<std::uint8_t, kMaterialCount> kWeight = {
    0,    // Empty
    3,    // Sand
    2,    // Water
    255,  // Stone
    255,  // Wood
    255,  // Fire
    1,    // Smoke
};

// Hạt mover có chiếm được chỗ của target bằng cách đổi chỗ không?
constexpr bool canDisplace(Material mover, Material target) {
    return kWeight[static_cast<std::size_t>(mover)] >
           kWeight[static_cast<std::size_t>(target)];
}

}  // namespace sim
