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
    }
    return {"Unknown", {255, 0, 255, 255}};
}
