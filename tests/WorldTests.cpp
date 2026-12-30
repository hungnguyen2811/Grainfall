#include "sim/World.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>

using sim::Cell;
using sim::Material;
using sim::Rng;
using sim::World;

namespace {

// Rải ngẫu nhiên: khoảng một nửa số ô là cát hoặc nước, và một ít đá.
void fillRandomly(World& world, std::uint32_t seed) {
    Rng rng(seed);
    for (int y = 0; y < world.height(); ++y) {
        for (int x = 0; x < world.width(); ++x) {
            if (rng.coinFlip()) {
                world.set(x, y, rng.coinFlip() ? Material::Sand : Material::Water);
            } else if (rng.coinFlip() && rng.coinFlip() && rng.coinFlip()) {
                world.set(x, y, Material::Stone);
            }
        }
    }
}

bool sameCells(const World& a, const World& b) {
    return std::ranges::equal(a.cells(), b.cells(), {}, &Cell::material, &Cell::material);
}

}  // namespace

// --- Lưới ---------------------------------------------------------------------

TEST_CASE("new world is empty") {
    const World world(4, 3, 1);
    CHECK(world.width() == 4);
    CHECK(world.height() == 3);
    CHECK(world.count(Material::Empty) == 12);
}

TEST_CASE("contains accepts only coordinates inside the grid") {
    const World world(4, 3, 1);
    CHECK(world.contains(0, 0));
    CHECK(world.contains(3, 2));
    CHECK_FALSE(world.contains(-1, 0));
    CHECK_FALSE(world.contains(0, -1));
    CHECK_FALSE(world.contains(4, 0));
    CHECK_FALSE(world.contains(0, 3));
}

TEST_CASE("set changes only the requested cell") {
    World world(4, 3, 1);
    world.set(2, 1, Material::Stone);
    CHECK(world.at(2, 1) == Material::Stone);
    CHECK(world.count(Material::Stone) == 1);
}

TEST_CASE("clear removes every particle") {
    World world(20, 20, 1);
    fillRandomly(world, 1);
    REQUIRE(world.count(Material::Empty) < 400);
    world.clear();
    CHECK(world.count(Material::Empty) == 400);
}

// --- Cọ vẽ --------------------------------------------------------------------

TEST_CASE("brush of radius 0 paints one cell") {
    World world(9, 9, 1);
    world.paintCircle(4, 4, 0, Material::Sand);
    CHECK(world.at(4, 4) == Material::Sand);
    CHECK(world.count(Material::Sand) == 1);
}

TEST_CASE("brush paints a round shape") {
    World world(9, 9, 1);
    world.paintCircle(4, 4, 3, Material::Sand);
    CHECK(world.at(7, 4) == Material::Sand);
    CHECK(world.at(4, 1) == Material::Sand);
    CHECK(world.at(7, 7) == Material::Empty);  // góc của hình vuông bao quanh
}

TEST_CASE("brush overwrites and erases") {
    World world(9, 9, 1);
    world.paintCircle(4, 4, 2, Material::Sand);
    world.paintCircle(4, 4, 2, Material::Stone);
    CHECK(world.count(Material::Sand) == 0);
    world.paintCircle(4, 4, 2, Material::Empty);
    CHECK(world.count(Material::Empty) == 81);
}

TEST_CASE("brush is clipped at the grid edges") {
    World world(5, 5, 1);
    world.paintCircle(0, 0, 1, Material::Sand);
    CHECK(world.count(Material::Sand) == 3);
    world.paintCircle(-50, 70, 2, Material::Sand);
    CHECK(world.count(Material::Sand) == 3);
}

TEST_CASE("fast mouse drag leaves no gaps") {
    World world(20, 20, 1);

    SUBCASE("horizontal") {
        world.paintLine(2, 5, 17, 5, 0, Material::Stone);
        CHECK(world.count(Material::Stone) == 16);
        for (int x = 2; x <= 17; ++x) {
            CHECK(world.at(x, 5) == Material::Stone);
        }
    }
    SUBCASE("steep, drawn upwards") {
        world.paintLine(8, 18, 4, 1, 0, Material::Stone);
        for (int y = 1; y <= 18; ++y) {
            bool rowHasStone = false;
            for (int x = 0; x < world.width(); ++x) {
                rowHasStone = rowHasStone || world.at(x, y) == Material::Stone;
            }
            CHECK(rowHasStone);
        }
        CHECK(world.at(8, 18) == Material::Stone);
        CHECK(world.at(4, 1) == Material::Stone);
    }
    SUBCASE("single point") {
        world.paintLine(3, 3, 3, 3, 0, Material::Stone);
        CHECK(world.count(Material::Stone) == 1);
    }
}

// --- Cát và đá ----------------------------------------------------------------

TEST_CASE("sand falls exactly one cell per step") {
    World world(5, 10, 1);
    world.set(2, 0, Material::Sand);
    for (int y = 1; y < world.height(); ++y) {
        world.step();
        CHECK(world.at(2, y) == Material::Sand);
        CHECK(world.count(Material::Sand) == 1);
    }
}

TEST_CASE("a column of sand falls together") {
    World world(5, 10, 1);
    world.set(2, 0, Material::Sand);
    world.set(2, 1, Material::Sand);
    world.set(2, 2, Material::Sand);
    world.step();
    CHECK(world.at(2, 0) == Material::Empty);
    CHECK(world.at(2, 1) == Material::Sand);
    CHECK(world.at(2, 2) == Material::Sand);
    CHECK(world.at(2, 3) == Material::Sand);
}

TEST_CASE("sand rests on the floor") {
    World world(5, 4, 1);
    world.set(2, 2, Material::Sand);
    world.step();
    REQUIRE(world.at(2, 3) == Material::Sand);
    world.step();
    CHECK(world.at(2, 3) == Material::Sand);
}

TEST_CASE("stone never moves") {
    World world(5, 5, 1);
    world.set(2, 1, Material::Stone);
    world.step();
    CHECK(world.at(2, 1) == Material::Stone);
}

TEST_CASE("blocked sand slides diagonally") {
    World world(3, 2, 1);
    world.set(1, 0, Material::Sand);
    world.set(1, 1, Material::Stone);

    SUBCASE("to the left when the right side is blocked") {
        world.set(2, 1, Material::Stone);
        world.step();
        CHECK(world.at(0, 1) == Material::Sand);
    }
    SUBCASE("to the right when the left side is blocked") {
        world.set(0, 1, Material::Stone);
        world.step();
        CHECK(world.at(2, 1) == Material::Sand);
    }
    SUBCASE("nowhere when both sides are blocked") {
        world.set(0, 1, Material::Stone);
        world.set(2, 1, Material::Stone);
        world.step();
        CHECK(world.at(1, 0) == Material::Sand);
    }
}

TEST_CASE("sand does not leak through a diagonal stone wall") {
    // S #        Hạt cát S không được chui qua khe chéo giữa hai viên đá.
    // # .
    World world(2, 2, 1);
    world.set(0, 0, Material::Sand);
    world.set(1, 0, Material::Stone);
    world.set(0, 1, Material::Stone);
    SUBCASE("into air") {}
    SUBCASE("into water") { world.set(1, 1, Material::Water); }
    world.step();
    CHECK(world.at(0, 0) == Material::Sand);
}

TEST_CASE("particle counts never change") {
    World world(60, 40, 7);
    fillRandomly(world, 7);
    const int sandBefore = world.count(Material::Sand);
    const int waterBefore = world.count(Material::Water);
    const int stoneBefore = world.count(Material::Stone);
    REQUIRE(sandBefore > 0);
    REQUIRE(waterBefore > 0);
    REQUIRE(stoneBefore > 0);
    for (int i = 0; i < 200; ++i) {
        world.step();
        REQUIRE(world.count(Material::Sand) == sandBefore);
        REQUIRE(world.count(Material::Water) == waterBefore);
        REQUIRE(world.count(Material::Stone) == stoneBefore);
    }
}

// --- Nước ---------------------------------------------------------------------

TEST_CASE("water falls exactly one cell per step") {
    World world(5, 10, 1);
    world.set(2, 0, Material::Water);
    for (int y = 1; y < world.height(); ++y) {
        world.step();
        CHECK(world.at(2, y) == Material::Water);
        CHECK(world.count(Material::Water) == 1);
    }
}

TEST_CASE("blocked water flows sideways and moves only once per step") {
    // Nếu nước bị xử lý hai lần trong một bước, nó sẽ chảy xa hơn kWaterSpread.
    const int start = 50;
    World world(101, 1, 3);
    for (int i = 0; i < 50; ++i) {
        world.clear();
        world.set(start, 0, Material::Water);
        world.step();
        REQUIRE(world.count(Material::Water) == 1);
        const bool wentLeft = world.at(start - World::kWaterSpread, 0) == Material::Water;
        const bool wentRight = world.at(start + World::kWaterSpread, 0) == Material::Water;
        CHECK((wentLeft || wentRight));
    }
}

TEST_CASE("water flows away from a wall") {
    World world(10, 1, 1);
    world.set(1, 0, Material::Stone);
    world.set(2, 0, Material::Water);
    world.step();
    CHECK(world.at(2 + World::kWaterSpread, 0) == Material::Water);
}

TEST_CASE("water does not pass through stone") {
    World world(5, 1, 1);
    world.set(1, 0, Material::Stone);
    world.set(2, 0, Material::Water);
    world.set(3, 0, Material::Stone);
    world.step();
    CHECK(world.at(2, 0) == Material::Water);
}

TEST_CASE("flowing water stops above a gap and falls into it") {
    // W . . .    Hố nằm ở cột 2. Nước không được bay qua hố.
    // # # . #
    World world(4, 2, 1);
    world.set(0, 0, Material::Water);
    world.set(0, 1, Material::Stone);
    world.set(1, 1, Material::Stone);
    world.set(3, 1, Material::Stone);
    world.step();
    CHECK(world.at(2, 0) == Material::Water);
    world.step();
    CHECK(world.at(2, 1) == Material::Water);
}

TEST_CASE("water settles into a flat surface") {
    // Cột nước 40 ô trong bể rộng 20 ô phải lấp đầy đúng hai hàng dưới cùng.
    World world(20, 40, 5);
    for (int y = 0; y < 40; ++y) {
        world.set(10, y, Material::Water);
    }
    for (int i = 0; i < 1000; ++i) {
        world.step();
    }
    for (int x = 0; x < world.width(); ++x) {
        CHECK(world.at(x, 38) == Material::Water);
        CHECK(world.at(x, 39) == Material::Water);
    }
}

// --- Cát và nước --------------------------------------------------------------

TEST_CASE("sand sinks through water one cell per step") {
    World world(1, 6, 1);
    world.set(0, 0, Material::Sand);
    for (int y = 1; y < 6; ++y) {
        world.set(0, y, Material::Water);
    }
    for (int y = 1; y < 6; ++y) {
        world.step();
        CHECK(world.at(0, y) == Material::Sand);
        CHECK(world.at(0, y - 1) == Material::Water);
        CHECK(world.count(Material::Water) == 5);
    }
}

TEST_CASE("blocked sand slides diagonally into water") {
    World world(2, 2, 1);
    world.set(0, 0, Material::Sand);
    world.set(0, 1, Material::Stone);
    world.set(1, 1, Material::Water);
    world.step();
    CHECK(world.at(1, 1) == Material::Sand);
    CHECK(world.count(Material::Water) == 1);
}

TEST_CASE("displaced water moves only once per step") {
    // Hai hạt cát chồng nhau không được đẩy cùng một ô nước lên hai lần.
    World world(1, 3, 1);
    world.set(0, 0, Material::Sand);
    world.set(0, 1, Material::Sand);
    world.set(0, 2, Material::Water);
    world.step();
    CHECK(world.at(0, 0) == Material::Sand);
    CHECK(world.at(0, 1) == Material::Water);
    CHECK(world.at(0, 2) == Material::Sand);
    world.step();
    CHECK(world.at(0, 0) == Material::Water);
    CHECK(world.at(0, 1) == Material::Sand);
}

TEST_CASE("water never sinks below sand") {
    World world(1, 3, 1);
    world.set(0, 1, Material::Water);
    world.set(0, 2, Material::Sand);
    world.step();
    CHECK(world.at(0, 1) == Material::Water);
    CHECK(world.at(0, 2) == Material::Sand);
}

// --- Ngẫu nhiên và thiên lệch -------------------------------------------------

TEST_CASE("sand slides left and right equally often") {
    World world(3, 2, 42);
    int left = 0;
    const int trials = 2000;
    for (int i = 0; i < trials; ++i) {
        world.clear();
        world.set(1, 0, Material::Sand);
        world.set(1, 1, Material::Stone);
        world.step();
        if (world.at(0, 1) == Material::Sand) {
            ++left;
        }
    }
    CHECK(left > trials * 45 / 100);
    CHECK(left < trials * 55 / 100);
}

TEST_CASE("two grains competing for one gap win equally often") {
    // S . S      Cả hai hạt chỉ có thể trượt vào ô trống ở giữa hàng dưới.
    // # . #
    World world(3, 2, 42);
    int leftGrainWins = 0;
    const int trials = 2000;
    for (int i = 0; i < trials; ++i) {
        world.clear();
        world.set(0, 0, Material::Sand);
        world.set(2, 0, Material::Sand);
        world.set(0, 1, Material::Stone);
        world.set(2, 1, Material::Stone);
        world.step();
        REQUIRE(world.at(1, 1) == Material::Sand);
        if (world.at(0, 0) == Material::Empty) {
            ++leftGrainWins;
        }
    }
    CHECK(leftGrainWins > trials * 45 / 100);
    CHECK(leftGrainWins < trials * 55 / 100);
}

TEST_CASE("a water column spreads left and right equally") {
    World world(121, 30, 42);
    const int center = 60;
    int left = 0;
    int right = 0;
    for (int trial = 0; trial < 200; ++trial) {
        world.clear();
        for (int y = 0; y < world.height(); ++y) {
            world.set(center, y, Material::Water);
        }
        for (int i = 0; i < 12; ++i) {
            world.step();
        }
        for (int y = 0; y < world.height(); ++y) {
            for (int x = 0; x < world.width(); ++x) {
                if (world.at(x, y) == Material::Water) {
                    left += x < center ? 1 : 0;
                    right += x > center ? 1 : 0;
                }
            }
        }
    }
    const int total = left + right;
    REQUIRE(total > 1000);
    CHECK(left > total * 48 / 100);
    CHECK(left < total * 52 / 100);
}

TEST_CASE("the same seed gives the same result") {
    World a(60, 40, 123);
    World b(60, 40, 123);
    World other(60, 40, 456);
    for (World* world : {&a, &b, &other}) {
        fillRandomly(*world, 9);
    }
    REQUIRE(a.count(Material::Sand) > 0);
    for (int i = 0; i < 20; ++i) {
        a.step();
        b.step();
        other.step();
    }
    CHECK(sameCells(a, b));
    CHECK_FALSE(sameCells(a, other));
}
