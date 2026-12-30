#pragma once

#include <cstdint>

namespace sim {

// Mỗi ô của lưới chứa đúng một vật liệu.
// Dùng std::uint8_t để mỗi ô chỉ tốn 1 byte.
enum class Material : std::uint8_t {
    Empty,
    Sand,
    Water,
    Stone,
};

// Hạt mover có chiếm được chỗ của target bằng cách đổi chỗ không?
// Cát nặng hơn nước nên đẩy được nước lên trên.
constexpr bool canDisplace(Material mover, Material target) {
    return target == Material::Empty ||
           (mover == Material::Sand && target == Material::Water);
}

}  // namespace sim
