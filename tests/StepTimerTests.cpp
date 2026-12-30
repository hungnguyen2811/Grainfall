#include "sim/StepTimer.h"

#include <doctest/doctest.h>

using sim::StepTimer;

// Các số dưới đây (64, 1/32, 1/128...) biểu diễn chính xác được trong hệ nhị phân,
// nên phép so sánh không bị sai số làm tròn.

TEST_CASE("timer converts elapsed time into steps") {
    StepTimer timer(64.0, 100);
    CHECK(timer.advance(1.0 / 32.0) == 2);
    CHECK(timer.advance(1.0) == 64);
}

TEST_CASE("timer keeps leftover time for the next frame") {
    StepTimer timer(64.0, 100);
    CHECK(timer.advance(1.0 / 128.0) == 0);
    CHECK(timer.advance(1.0 / 128.0) == 1);
}

TEST_CASE("timer caps the steps of a slow frame and drops the backlog") {
    StepTimer timer(64.0, 8);
    CHECK(timer.advance(10.0) == 8);
    CHECK(timer.advance(0.0) == 0);
}
