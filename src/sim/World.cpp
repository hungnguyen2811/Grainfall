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
      cells_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height)),
      rng_(seed) {
    assert(width > 0 && height > 0);
}

bool World::contains(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

Material World::at(int x, int y) const {
    return cells_[indexOf(x, y)].material;
}

void World::set(int x, int y, Material material) {
    cells_[indexOf(x, y)] = Cell{material};
}

int World::count(Material material) const {
    return static_cast<int>(std::ranges::count(cells_, material, &Cell::material));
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
    std::ranges::fill(cells_, Cell{});
}

void World::step() {
    for (Cell& cell : cells_) {
        cell.moved = false;
    }

    // Quét từ dưới lên, để cả một cột cát rơi cùng lúc: hạt bên dưới dời đi trước,
    // nhường chỗ cho hạt bên trên.
    for (int y = height_ - 1; y >= 0; --y) {
        // Khi hai hạt tranh một ô, hạt được quét trước sẽ thắng.
        // Đổi hướng quét ngẫu nhiên để không bên nào được ưu tiên.
        const bool leftToRight = rng_.coinFlip();
        for (int i = 0; i < width_; ++i) {
            const int x = leftToRight ? i : width_ - 1 - i;
            updateCell(x, y);
        }
    }
}

void World::updateCell(int x, int y) {
    const Cell& cell = cells_[indexOf(x, y)];
    if (cell.moved) {
        return;
    }
    switch (cell.material) {
        case Material::Sand:
            updateSand(x, y);
            break;
        case Material::Water:
            updateWater(x, y);
            break;
        case Material::Empty:
        case Material::Stone:
            break;
    }
}

void World::updateSand(int x, int y) {
    if (tryMove(x, y, x, y + 1)) {
        return;
    }
    const int side = randomSide();
    if (trySlide(x, y, side)) {
        return;
    }
    trySlide(x, y, -side);
}

void World::updateWater(int x, int y) {
    if (tryMove(x, y, x, y + 1)) {
        return;
    }
    const int side = randomSide();
    if (tryFlow(x, y, side)) {
        return;
    }
    tryFlow(x, y, -side);
}

bool World::trySlide(int x, int y, int side) {
    return canEnter(at(x, y), x + side, y) && tryMove(x, y, x + side, y + 1);
}

bool World::tryFlow(int x, int y, int side) {
    const Material mover = at(x, y);
    int targetX = x;
    for (int i = 0; i < kWaterSpread && canEnter(mover, targetX + side, y); ++i) {
        targetX += side;
        if (canEnter(mover, targetX, y + 1)) {
            break;  // gặp hố thì dừng, bước sau sẽ rơi xuống
        }
    }
    return targetX != x && tryMove(x, y, targetX, y);
}

bool World::canEnter(Material mover, int x, int y) const {
    return contains(x, y) && canDisplace(mover, at(x, y));
}

bool World::tryMove(int fromX, int fromY, int toX, int toY) {
    if (!canEnter(at(fromX, fromY), toX, toY)) {
        return false;
    }
    Cell& from = cells_[indexOf(fromX, fromY)];
    Cell& to = cells_[indexOf(toX, toY)];
    if (to.moved) {
        return false;  // hạt ở ô đích đã di chuyển rồi, không được đẩy nó lần nữa
    }
    std::swap(from, to);
    to.moved = true;
    from.moved = from.material != Material::Empty;  // hạt bị đẩy ngược lại, nếu có
    return true;
}

int World::randomSide() {
    return rng_.coinFlip() ? 1 : -1;
}

std::size_t World::indexOf(int x, int y) const {
    assert(contains(x, y));
    return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(x);
}

}  // namespace sim
