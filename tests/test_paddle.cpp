#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <stdexcept>
#include "paddle.h"

using Catch::Approx;

TEST_CASE("Paddle stores position and size", "[paddle]")
{
    Paddle paddle({320.f, 500.f}, {100.f, 20.f}, 10.f);

    CHECK(paddle.getX() == Approx(320.f));
    CHECK(paddle.getY() == Approx(500.f));
    CHECK(paddle.getWidth() == Approx(100.f));
    CHECK(paddle.getHeight() == Approx(20.f));
}

TEST_CASE("Paddle rejects a size that is not positive", "[paddle]")
{
    CHECK_THROWS_AS(Paddle({0.f, 0.f}, {0.f, 20.f}, 10.f), std::invalid_argument);
    CHECK_THROWS_AS(Paddle({0.f, 0.f}, {100.f, -5.f}, 10.f), std::invalid_argument);
}

TEST_CASE("Paddle moves by its speed, only horizontally", "[paddle]")
{
    Paddle paddle({320.f, 500.f}, {100.f, 20.f}, 10.f);

    paddle.moveRight();
    CHECK(paddle.getX() == Approx(330.f));
    CHECK(paddle.getY() == Approx(500.f));

    paddle.moveLeft();
    paddle.moveLeft();
    CHECK(paddle.getX() == Approx(310.f));
    CHECK(paddle.getY() == Approx(500.f));
}

TEST_CASE("setPosition moves the paddle", "[paddle]")
{
    Paddle paddle({0.f, 0.f}, {100.f, 20.f}, 10.f);

    paddle.setPosition({123.f, 456.f});

    CHECK(paddle.getX() == Approx(123.f));
    CHECK(paddle.getY() == Approx(456.f));
}

TEST_CASE("clampToBounds keeps the paddle inside the window", "[paddle]")
{
    const sf::Vector2f window(800.f, 600.f);
    Paddle paddle({320.f, 500.f}, {100.f, 20.f}, 10.f);

    SECTION("too far left is pushed back to x = 0")
    {
        paddle.setPosition({-30.f, 500.f});
        paddle.clampToBounds(window);
        CHECK(paddle.getX() == Approx(0.f));
    }
    SECTION("too far right is pushed back so the right edge touches the wall")
    {
        paddle.setPosition({790.f, 500.f});
        paddle.clampToBounds(window);
        CHECK(paddle.getX() == Approx(700.f));
    }
    SECTION("a paddle that is already inside is left alone")
    {
        paddle.clampToBounds(window);
        CHECK(paddle.getX() == Approx(320.f));
        CHECK(paddle.getY() == Approx(500.f));
    }
    SECTION("clamping never changes y")
    {
        paddle.setPosition({-30.f, 500.f});
        paddle.clampToBounds(window);
        CHECK(paddle.getY() == Approx(500.f));
    }
}

TEST_CASE("Repeated moves followed by clamping stop at the walls", "[paddle]")
{
    const sf::Vector2f window(800.f, 600.f);
    Paddle paddle({20.f, 500.f}, {100.f, 20.f}, 10.f);

    for (int i = 0; i < 10; ++i)
    {
        paddle.moveLeft();
        paddle.clampToBounds(window);
    }

    CHECK(paddle.getX() == Approx(0.f));
}
