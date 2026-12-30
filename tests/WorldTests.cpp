#include "sim/World.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>

using sim::Material;
using sim::Rng;
using sim::World;

namespace {

// Rải cát ngẫu nhiên lên khoảng một nửa số ô, và một ít đá.
void fillRandomly(World& world, std::uint32_t seed) {
    Rng rng(seed);
    for (int y = 0; y < world.height(); ++y) {
        for (int x = 0; x < world.width(); ++x) {
            if (rng.coinFlip()) {
                world.set(x, y, Material::Sand);
            } else if (rng.coinFlip() && rng.coinFlip() && rng.coinFlip()) {
                world.set(x, y, Material::Stone);
            }
        }
    }
}

bool sameCells(const World& a, const World& b) {
    return std::ranges::equal(a.cells(), b.cells());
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
    world.step();
    CHECK(world.at(0, 0) == Material::Sand);
}

TEST_CASE("sand count never changes") {
    World world(60, 40, 7);
    fillRandomly(world, 7);
    const int sandBefore = world.count(Material::Sand);
    const int stoneBefore = world.count(Material::Stone);
    REQUIRE(sandBefore > 0);
    REQUIRE(stoneBefore > 0);
    for (int i = 0; i < 200; ++i) {
        world.step();
        REQUIRE(world.count(Material::Sand) == sandBefore);
        REQUIRE(world.count(Material::Stone) == stoneBefore);
    }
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
