#pragma once

#include <cstdint>

namespace sim {

// Mỗi ô của lưới chứa đúng một vật liệu.
// Dùng std::uint8_t để mỗi ô chỉ tốn 1 byte.
enum class Material : std::uint8_t {
    Empty,
    Sand,
    Stone,
};

}  // namespace sim
