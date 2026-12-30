// Đo thời gian của một bước mô phỏng, không cần cửa sổ.
// Nhớ chạy bản Release: số liệu của bản Debug không có ý nghĩa.

#include "sim/World.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace {

using sim::Material;
using sim::World;

constexpr std::uint32_t kSeed = 1;
constexpr int kStepsPerRun = 20;
constexpr int kRuns = 5;

struct GridSize {
    int width;
    int height;
};

constexpr GridSize kSizes[] = {{400, 250}, {800, 500}, {1600, 1000}};

// Lưới trống: chi phí tối thiểu của việc quét.
World makeEmpty(GridSize size) {
    return World(size.width, size.height, kSeed);
}

// Đã lắng: 1/4 dưới cùng là cát, 1/4 tiếp theo là nước, không gì di chuyển được.
World makeSettled(GridSize size) {
    World world(size.width, size.height, kSeed);
    for (int y = size.height / 2; y < size.height; ++y) {
        const Material material = y < size.height * 3 / 4 ? Material::Water : Material::Sand;
        for (int x = 0; x < size.width; ++x) {
            world.set(x, y, material);
        }
    }
    return world;
}

// Cảnh giống lúc chơi thật: đáy đã lắng, một dòng cát và một dòng nước đang đổ,
// một khối gỗ đang cháy và một đám khói. Phần còn lại trống.
World makeScene(GridSize size) {
    World world(size.width, size.height, kSeed);
    // Tô một hình chữ nhật, tọa độ tính bằng phần trăm của lưới.
    const auto fill = [&](int left, int top, int right, int bottom, Material material) {
        for (int y = size.height * top / 100; y < size.height * bottom / 100; ++y) {
            for (int x = size.width * left / 100; x < size.width * right / 100; ++x) {
                world.set(x, y, material);
            }
        }
    };
    fill(0, 88, 100, 100, Material::Sand);
    fill(0, 75, 100, 88, Material::Water);
    fill(20, 0, 25, 60, Material::Sand);
    fill(40, 0, 45, 60, Material::Water);
    fill(60, 40, 80, 45, Material::Wood);
    fill(60, 40, 64, 45, Material::Fire);
    fill(60, 20, 80, 35, Material::Smoke);
    return world;
}

// Hỗn loạn: mọi vật liệu trộn ngẫu nhiên, gần như ô nào cũng hoạt động.
World makeBusy(GridSize size) {
    constexpr std::array kMix = {
        Material::Sand,  Material::Sand, Material::Water, Material::Water,
        Material::Stone, Material::Wood, Material::Fire,  Material::Smoke,
        Material::Empty, Material::Empty,
    };
    World world(size.width, size.height, kSeed);
    sim::Rng rng(kSeed);
    for (int y = 0; y < size.height; ++y) {
        for (int x = 0; x < size.width; ++x) {
            const int pick = rng.between(0, static_cast<int>(kMix.size()) - 1);
            world.set(x, y, kMix[static_cast<std::size_t>(pick)]);
        }
    }
    return world;
}

// Trung vị ít bị ảnh hưởng bởi vài lần chạy chậm bất thường hơn trung bình cộng.
double medianMillisecondsPerStep(const World& start) {
    using Clock = std::chrono::steady_clock;
    std::vector<double> results;
    for (int run = 0; run < kRuns; ++run) {
        World world = start;  // lần nào cũng bắt đầu từ cùng một trạng thái
        const auto begin = Clock::now();
        for (int i = 0; i < kStepsPerRun; ++i) {
            world.step();
        }
        const std::chrono::duration<double, std::milli> elapsed = Clock::now() - begin;
        results.push_back(elapsed.count() / kStepsPerRun);
    }
    std::ranges::nth_element(results, results.begin() + kRuns / 2);
    return results[kRuns / 2];
}

}  // namespace

int main() {
    std::printf("Milliseconds per step (median of %d runs, %d steps each)\n\n", kRuns,
                kStepsPerRun);
    std::printf("%-12s %10s %10s %10s %10s\n", "grid", "empty", "settled", "scene", "busy");
    for (const GridSize size : kSizes) {
        std::printf("%4d x %-5d %10.3f %10.3f %10.3f %10.3f\n", size.width, size.height,
                    medianMillisecondsPerStep(makeEmpty(size)),
                    medianMillisecondsPerStep(makeSettled(size)),
                    medianMillisecondsPerStep(makeScene(size)),
                    medianMillisecondsPerStep(makeBusy(size)));
    }
}
