#pragma once

#include "sim/Material.h"

#include <raylib.h>

// Tên và màu của vật liệu. Phần mô phỏng không cần biết những thứ này.
struct MaterialStyle {
    const char* name;
    Color color;
};

constexpr MaterialStyle styleOf(sim::Material material) {
    switch (material) {
        case sim::Material::Empty: return {"Empty", {16, 18, 24, 255}};
        case sim::Material::Sand:  return {"Sand", {226, 190, 112, 255}};
        case sim::Material::Water: return {"Water", {62, 128, 214, 255}};
        case sim::Material::Stone: return {"Stone", {118, 122, 132, 255}};
        case sim::Material::Wood:  return {"Wood", {122, 78, 46, 255}};
        case sim::Material::Fire:  return {"Fire", {255, 200, 64, 255}};
        case sim::Material::Smoke: return {"Smoke", {150, 150, 158, 255}};
    }
    return {"Unknown", {255, 0, 255, 255}};
}

// Màu của một ô. Lửa và khói đổi màu dần theo tuổi thọ còn lại (life).
inline Color colorOf(sim::Material material, int life) {
    const Color color = styleOf(material).color;
    const int maxLife = sim::lifetimeOf(material).max;
    if (maxLife == 0) {
        return color;
    }
    const float remaining = static_cast<float>(life) / static_cast<float>(maxLife);
    const Color faded = material == sim::Material::Fire
                            ? Color{190, 40, 20, 255}  // lửa sắp tắt: đỏ sẫm
                            : styleOf(sim::Material::Empty).color;  // khói tan vào nền
    return ColorLerp(faded, color, remaining);
}
