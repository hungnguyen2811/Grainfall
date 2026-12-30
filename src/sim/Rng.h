#pragma once

#include <cstdint>
#include <random>

namespace sim {

// Bộ sinh số ngẫu nhiên có seed: cùng seed thì cho cùng một dãy số.
class Rng {
public:
    explicit Rng(std::uint32_t seed) : engine_(seed) {}

    // Tung đồng xu: true và false có xác suất bằng nhau.
    bool coinFlip() { return (engine_() & 1u) != 0; }

    // Số nguyên ngẫu nhiên trong đoạn [min, max].
    int between(int min, int max) {
        const auto count = static_cast<std::uint32_t>(max - min + 1);
        return min + static_cast<int>(engine_() % count);
    }

    // Trả về true với xác suất 1/n.
    bool oneIn(int n) { return between(1, n) == 1; }

private:
    std::mt19937 engine_;
};

}  // namespace sim
