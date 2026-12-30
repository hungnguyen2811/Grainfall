#include "sim/ActivityMap.h"

#include <doctest/doctest.h>

using sim::ActivityMap;

namespace {

constexpr int kSize = ActivityMap::kChunkSize;

int countAwake(const ActivityMap& map) {
    int awake = 0;
    for (int row = 0; row < map.rows(); ++row) {
        for (int column = 0; column < map.columns(); ++column) {
            awake += map.isAwake(column, row) ? 1 : 0;
        }
    }
    return awake;
}

}  // namespace

TEST_CASE("activity map covers grids that are not a multiple of the chunk size") {
    const ActivityMap map(2 * kSize + 1, kSize);
    CHECK(map.columns() == 3);
    CHECK(map.rows() == 1);
}

TEST_CASE("everything is asleep at first") {
    ActivityMap map(4 * kSize, 4 * kSize);
    map.beginStep();
    CHECK(countAwake(map) == 0);
}

TEST_CASE("a woken chunk stays awake for the next step only") {
    ActivityMap map(4 * kSize, 4 * kSize);
    map.wake(kSize + kSize / 2, kSize / 2);
    CHECK(map.isAwake(1, 0));
    map.beginStep();
    CHECK(map.isAwake(1, 0));
    CHECK(countAwake(map) == 1);
    map.beginStep();
    CHECK(countAwake(map) == 0);
}

TEST_CASE("a change at a chunk edge also wakes the neighbors") {
    ActivityMap map(4 * kSize, 4 * kSize);
    SUBCASE("left edge") {
        map.wake(kSize, kSize + kSize / 2);
        CHECK(map.isAwake(0, 1));
        CHECK(map.isAwake(1, 1));
        CHECK(countAwake(map) == 2);
    }
    SUBCASE("bottom right corner") {
        map.wake(2 * kSize - 1, 2 * kSize - 1);
        CHECK(map.isAwake(1, 1));
        CHECK(map.isAwake(2, 1));
        CHECK(map.isAwake(1, 2));
        CHECK(map.isAwake(2, 2));
        CHECK(countAwake(map) == 4);
    }
    SUBCASE("grid corner") {
        map.wake(0, 0);
        CHECK(countAwake(map) == 1);
    }
}
