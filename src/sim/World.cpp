#include "sim/World.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <utility>

namespace sim {

World::World(int width, int height, std::uint32_t seed)
    : width_(width),
      height_(height),
      cells_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height),
             Material::Empty),
      rng_(seed) {
    assert(width > 0 && height > 0);
}

bool World::contains(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

Material World::at(int x, int y) const {
    return cells_[indexOf(x, y)];
}

void World::set(int x, int y, Material material) {
    cells_[indexOf(x, y)] = material;
}

int World::count(Material material) const {
    return static_cast<int>(std::ranges::count(cells_, material));
}

void World::paintCircle(int centerX, int centerY, int radius, Material material) {
    for (int dy = -radius; dy <= radius; ++dy) {
        for (int dx = -radius; dx <= radius; ++dx) {
            const bool insideCircle = dx * dx + dy * dy <= radius * radius;
            if (insideCircle && contains(centerX + dx, centerY + dy)) {
                set(centerX + dx, centerY + dy, material);
            }
        }
    }
}

void World::paintLine(int x0, int y0, int x1, int y1, int radius, Material material) {
    // Đi từng ô dọc theo cạnh dài hơn, nên hai điểm liên tiếp luôn kề nhau.
    const int steps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
    for (int i = 0; i <= steps; ++i) {
        const float t = steps == 0 ? 0.0f : static_cast<float>(i) / static_cast<float>(steps);
        const float x = std::lerp(static_cast<float>(x0), static_cast<float>(x1), t);
        const float y = std::lerp(static_cast<float>(y0), static_cast<float>(y1), t);
        paintCircle(static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y)),
                    radius, material);
    }
}

void World::clear() {
    std::ranges::fill(cells_, Material::Empty);
}

void World::step() {
    // Quét từ dưới lên: hạt vừa rơi xuống nằm ở hàng đã quét xong,
    // nên không thể bị di chuyển lần thứ hai trong cùng một bước.
    for (int y = height_ - 1; y >= 0; --y) {
        // Khi hai hạt tranh một ô, hạt được quét trước sẽ thắng.
        // Đổi hướng quét ngẫu nhiên để không bên nào được ưu tiên.
        const bool leftToRight = rng_.coinFlip();
        for (int i = 0; i < width_; ++i) {
            const int x = leftToRight ? i : width_ - 1 - i;
            if (at(x, y) == Material::Sand) {
                updateSand(x, y);
            }
        }
    }
}

void World::updateSand(int x, int y) {
    if (tryMove(x, y, x, y + 1)) {
        return;
    }
    const int side = rng_.coinFlip() ? 1 : -1;
    if (trySlide(x, y, side)) {
        return;
    }
    trySlide(x, y, -side);
}

bool World::trySlide(int x, int y, int side) {
    return isEmpty(x + side, y) && tryMove(x, y, x + side, y + 1);
}

bool World::isEmpty(int x, int y) const {
    return contains(x, y) && at(x, y) == Material::Empty;
}

bool World::tryMove(int fromX, int fromY, int toX, int toY) {
    if (!isEmpty(toX, toY)) {
        return false;
    }
    std::swap(cells_[indexOf(fromX, fromY)], cells_[indexOf(toX, toY)]);
    return true;
}

std::size_t World::indexOf(int x, int y) const {
    assert(contains(x, y));
    return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(x);
}

}  // namespace sim
