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
    Wood,
    Fire,
    Smoke,
};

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

// Hạt mover có chiếm được chỗ của target bằng cách đổi chỗ không?
// Hạt nặng đẩy được hạt nhẹ hơn: cát nặng hơn nước, nước nặng hơn khói.
constexpr bool canDisplace(Material mover, Material target) {
    switch (target) {
        case Material::Empty:
            return true;
        case Material::Smoke:
            return mover == Material::Water || mover == Material::Sand;
        case Material::Water:
            return mover == Material::Sand;
        default:
            return false;  // cát, đá, gỗ và lửa không bị đẩy đi
    }
}

}  // namespace sim
