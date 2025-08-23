#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include <random>

int simulateRandomWalk(int steps, std::mt19937 &rng) {
    std::uniform_int_distribution<int> dist(0, 1);
    int position = 0;

    for (int i = 0; i < steps; ++i) {
        position += dist(rng) == 0 ? -1 : 1;
    }

    return position;
}

TEST_CASE("Random walk simulation works", "[random_walk]") {
    std::mt19937 rng(123);

    SECTION("Returns integer within expected range") {
        int result = simulateRandomWalk(100, rng);
        REQUIRE(std::abs(result) <= 100);
    }

    SECTION("Zero steps gives zero position") {
        int result = simulateRandomWalk(0, rng);
        REQUIRE(result == 0);
    }
}