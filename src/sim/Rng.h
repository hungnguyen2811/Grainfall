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

private:
    std::mt19937 engine_;
};

}  // namespace sim
