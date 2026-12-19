#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <stdexcept>
#include "window.h"

using Catch::Approx;

TEST_CASE("Window stores its size", "[window]")
{
    Window window({800.f, 600.f});

    CHECK(window.getSize().x == Approx(800.f));
    CHECK(window.getSize().y == Approx(600.f));
}

TEST_CASE("Window rejects a size that is not positive", "[window]")
{
    CHECK_THROWS_AS(Window({0.f, 600.f}), std::invalid_argument);
    CHECK_THROWS_AS(Window({800.f, 0.f}), std::invalid_argument);
    CHECK_THROWS_AS(Window({-800.f, 600.f}), std::invalid_argument);
    CHECK_THROWS_AS(Window({800.f, -1.f}), std::invalid_argument);
}
