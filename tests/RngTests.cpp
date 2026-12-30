#include "sim/Rng.h"

#include <doctest/doctest.h>

#include <array>

using sim::Rng;

TEST_CASE("between returns every value of the range and nothing else") {
    Rng rng(1);
    std::array<int, 4> seen{};
    for (int i = 0; i < 4000; ++i) {
        const int value = rng.between(3, 6);
        REQUIRE(value >= 3);
        REQUIRE(value <= 6);
        ++seen[static_cast<std::size_t>(value - 3)];
    }
    for (const int times : seen) {
        CHECK(times > 850);  // trung bình 1000
    }
}

TEST_CASE("oneIn is true about once in n calls") {
    Rng rng(1);
    int hits = 0;
    for (int i = 0; i < 10000; ++i) {
        hits += rng.oneIn(5) ? 1 : 0;
    }
    CHECK(hits > 1800);
    CHECK(hits < 2200);
}
