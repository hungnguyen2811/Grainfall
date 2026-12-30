#include "sim/World.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <utility>

namespace sim {

namespace {

struct Offset {
    int dx;
    int dy;
};

// Bốn ô kề bên: trên, dưới, trái, phải.
constexpr Offset kNeighbors[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

// Hướng dọc: y tăng xuống dưới.
constexpr int kUp = -1;
constexpr int kDown = 1;

}  // namespace

World::World(int width, int height, std::uint32_t seed)
    : width_(width),
      height_(height),
      cells_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height)),
      activity_(width, height),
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
    cells_[indexOf(x, y)] = makeCell(material);
    activity_.wake(x, y);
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
    activity_.beginStep();
    clearUpdatedFlags();

    // Quét từ dưới lên, để cả một cột cát rơi cùng lúc: hạt bên dưới dời đi trước,
    // nhường chỗ cho hạt bên trên.
    for (int y = height_ - 1; y >= 0; --y) {
        // Khi hai hạt tranh một ô, hạt được quét trước sẽ thắng.
        // Đổi hướng quét ngẫu nhiên để không bên nào được ưu tiên.
        const bool leftToRight = rng_.coinFlip();
        updateRow(y, leftToRight);
    }
}

void World::clearUpdatedFlags() {
    // Khối đang ngủ không có ô nào được đánh dấu, nên bỏ qua được.
    for (int y = 0; y < height_; ++y) {
        for (int chunk = 0; chunk < activity_.columns(); ++chunk) {
            if (!activity_.isAwake(chunk, y / ActivityMap::kChunkSize)) {
                continue;
            }
            const int first = chunk * ActivityMap::kChunkSize;
            const int end = std::min(first + ActivityMap::kChunkSize, width_);
            for (int x = first; x < end; ++x) {
                cells_[indexOf(x, y)].updated = false;
            }
        }
    }
}

void World::updateRow(int y, bool leftToRight) {
    for (int i = 0; i < activity_.columns(); ++i) {
        const int chunk = leftToRight ? i : activity_.columns() - 1 - i;
        if (!activity_.isAwake(chunk, y / ActivityMap::kChunkSize)) {
            continue;
        }
        const int first = chunk * ActivityMap::kChunkSize;
        const int last = std::min(first + ActivityMap::kChunkSize, width_) - 1;
        if (leftToRight) {
            for (int x = first; x <= last; ++x) {
                updateCell(x, y);
            }
        } else {
            for (int x = last; x >= first; --x) {
                updateCell(x, y);
            }
        }
    }
}

void World::updateCell(int x, int y) {
    const Cell& cell = cells_[indexOf(x, y)];
    if (cell.updated) {
        return;
    }
    switch (cell.material) {
        case Material::Sand:
            updateSand(x, y);
            break;
        case Material::Water:
            updateWater(x, y);
            break;
        case Material::Fire:
            updateFire(x, y);
            break;
        case Material::Smoke:
            updateSmoke(x, y);
            break;
        case Material::Empty:
        case Material::Stone:
        case Material::Wood:
            break;
    }
}

void World::updateSand(int x, int y) {
    if (tryFall(x, y)) {
        return;
    }
    const int side = chooseSide(canSlide(x, y, -1, kDown), canSlide(x, y, 1, kDown));
    if (side != 0) {
        tryMove(x, y, x + side, y + kDown);
    }
}

void World::updateWater(int x, int y) {
    if (tryFall(x, y)) {
        return;
    }
    const int side = chooseSide(canEnter(Material::Water, x - 1, y),
                                canEnter(Material::Water, x + 1, y));
    if (side != 0) {
        tryFlow(x, y, side);
    }
}

void World::updateFire(int x, int y) {
    for (const auto [dx, dy] : kNeighbors) {
        if (isMaterial(x + dx, y + dy, Material::Water)) {
            transform(x, y, Material::Smoke);
            return;
        }
    }
    for (const auto [dx, dy] : kNeighbors) {
        if (isMaterial(x + dx, y + dy, Material::Wood) && rng_.oneIn(kIgniteOneIn)) {
            transform(x + dx, y + dy, Material::Fire);
        }
    }
    survivesAging(x, y);
}

void World::updateSmoke(int x, int y) {
    if (!survivesAging(x, y) || !rng_.oneIn(kSmokeRiseOneIn)) {
        return;
    }
    const int side = randomSide();
    // Khoảng một nửa số lần khói bay chéo, để cột khói tỏa rộng dần.
    if (rng_.coinFlip() && trySlide(x, y, side, kUp)) {
        return;
    }
    if (tryMove(x, y, x, y + kUp) || trySlide(x, y, side, kUp) ||
        trySlide(x, y, -side, kUp)) {
        return;
    }
    // Bị trần chặn: lần sang ngang để tìm lối thoát.
    if (tryMove(x, y, x + side, y)) {
        return;
    }
    tryMove(x, y, x - side, y);
}

bool World::tryFall(int x, int y) {
    // Ô dưới có thể đi vào được nhưng hạt ở đó vừa di chuyển trong bước này.
    // Khi ấy hạt đứng chờ bước sau, vì nó không thật sự bị chặn.
    return tryMove(x, y, x, y + kDown) || canEnter(at(x, y), x, y + kDown);
}

bool World::canSlide(int x, int y, int side, int vertical) const {
    const Material mover = at(x, y);
    return canEnter(mover, x + side, y) && canEnter(mover, x + side, y + vertical) &&
           !cells_[indexOf(x + side, y + vertical)].updated;
}

bool World::trySlide(int x, int y, int side, int vertical) {
    return canSlide(x, y, side, vertical) && tryMove(x, y, x + side, y + vertical);
}

bool World::tryFlow(int x, int y, int side) {
    const Material mover = at(x, y);
    int targetX = x;
    for (int i = 0; i < kWaterSpread && canEnter(mover, targetX + side, y); ++i) {
        targetX += side;
        if (canEnter(mover, targetX, y + kDown)) {
            break;  // gặp hố thì dừng, bước sau sẽ rơi xuống
        }
    }
    return targetX != x && tryMove(x, y, targetX, y);
}

bool World::isMaterial(int x, int y, Material material) const {
    return contains(x, y) && at(x, y) == material;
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
    if (to.updated) {
        // Hạt ở ô đích đã di chuyển rồi, không được đẩy nó lần nữa.
        // Giữ khối này thức để bước sau thử lại.
        activity_.keepAwake(fromX, fromY);
        return false;
    }
    std::swap(from, to);
    to.updated = true;
    from.updated = from.material != Material::Empty;  // hạt bị đẩy ngược lại, nếu có
    activity_.wake(fromX, fromY);
    activity_.wake(toX, toY);
    return true;
}

Cell World::makeCell(Material material) {
    Cell cell{material};
    const Lifetime lifetime = lifetimeOf(material);
    if (lifetime.max > 0) {
        cell.life = static_cast<std::uint16_t>(rng_.between(lifetime.min, lifetime.max));
    }
    return cell;
}

void World::transform(int x, int y, Material material) {
    Cell& cell = cells_[indexOf(x, y)];
    cell = makeCell(material);
    // Đánh dấu để ô mới không hoạt động ngay trong bước này. Nhờ vậy lửa lan
    // tối đa một ô mỗi bước, bất kể thứ tự quét.
    cell.updated = true;
    activity_.wake(x, y);
}

bool World::survivesAging(int x, int y) {
    Cell& cell = cells_[indexOf(x, y)];
    --cell.life;
    if (cell.life > 0) {
        activity_.keepAwake(x, y);  // còn đang già đi, nên khối này chưa được ngủ
        return true;
    }
    cell = Cell{};
    activity_.wake(x, y);
    return false;
}

int World::randomSide() {
    return rng_.coinFlip() ? 1 : -1;
}

int World::chooseSide(bool canGoLeft, bool canGoRight) {
    if (canGoLeft && canGoRight) {
        return randomSide();
    }
    // Chỉ tung đồng xu khi thật sự có hai lựa chọn. Hạt bị kẹt không dùng số ngẫu
    // nhiên nào, nên bỏ qua nó (khi khối ngủ) không làm kết quả thay đổi.
    return canGoLeft ? -1 : canGoRight ? 1 : 0;
}

std::size_t World::indexOf(int x, int y) const {
    assert(contains(x, y));
    return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(x);
}

}  // namespace sim
