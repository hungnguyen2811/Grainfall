#pragma once

#include <cstdint>

namespace sim {

// Bộ sinh số ngẫu nhiên có seed: cùng seed thì cho cùng một dãy số.
// Dùng thuật toán SplitMix64: chỉ có 8 byte trạng thái và nhanh hơn std::mt19937.
class Rng {
public:
    explicit Rng(std::uint32_t seed) : state_(seed) {}

    // Tung đồng xu: true và false có xác suất bằng nhau.
    bool coinFlip() { return (next() & 1u) != 0; }

    // Số nguyên ngẫu nhiên trong đoạn [min, max].
    int between(int min, int max) {
        // Coi next() / 2^32 là một phân số trong [0, 1) rồi nhân với số lựa chọn.
        // Cách này cho kết quả như chia lấy dư, nhưng tránh phép chia chậm.
        const auto count = static_cast<std::uint64_t>(max - min + 1);
        return min + static_cast<int>((next() * count) >> 32);
    }

    // Trả về true với xác suất 1/n.
    bool oneIn(int n) { return between(1, n) == 1; }

private:
    std::uint32_t next() {
        state_ += 0x9E3779B97F4A7C15u;
        std::uint64_t mixed = state_;
        mixed = (mixed ^ (mixed >> 30)) * 0xBF58476D1CE4E5B9u;
        mixed = (mixed ^ (mixed >> 27)) * 0x94D049BB133111EBu;
        return static_cast<std::uint32_t>((mixed ^ (mixed >> 31)) >> 32);
    }

    std::uint64_t state_;
};

}  // namespace sim
