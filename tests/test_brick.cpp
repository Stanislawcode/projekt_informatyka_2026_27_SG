#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <stdexcept>
#include "brick.h"

using Catch::Approx;

TEST_CASE("Brick stores position, size, hp and points", "[brick]")
{
    Brick brick({10.f, 20.f}, {130.f, 25.f}, 3, 30);

    CHECK(brick.getPosition().x == Approx(10.f));
    CHECK(brick.getPosition().y == Approx(20.f));
    CHECK(brick.getSize().x == Approx(130.f));
    CHECK(brick.getSize().y == Approx(25.f));
    CHECK(brick.getHP() == 3);
    CHECK(brick.getPoints() == 30);
    CHECK_FALSE(brick.isDestroyed());
}

TEST_CASE("Brick rejects invalid constructor arguments", "[brick]")
{
    CHECK_THROWS_AS(Brick({0.f, 0.f}, {0.f, 25.f}, 1, 10), std::invalid_argument);
    CHECK_THROWS_AS(Brick({0.f, 0.f}, {130.f, -1.f}, 1, 10), std::invalid_argument);
    CHECK_THROWS_AS(Brick({0.f, 0.f}, {130.f, 25.f}, -1, 10), std::invalid_argument);
    CHECK_THROWS_AS(Brick({0.f, 0.f}, {130.f, 25.f}, 1, -10), std::invalid_argument);
}

TEST_CASE("Brick colour depends on its hit points", "[brick]")
{
    CHECK(Brick({0.f, 0.f}, {10.f, 10.f}, 1, 10).getFillColor() == sf::Color::Red);
    CHECK(Brick({0.f, 0.f}, {10.f, 10.f}, 2, 10).getFillColor() == sf::Color::Yellow);
    CHECK(Brick({0.f, 0.f}, {10.f, 10.f}, 3, 10).getFillColor() == sf::Color::Blue);
}

TEST_CASE("Each hit lowers hp by one and changes the colour", "[brick]")
{
    Brick brick({0.f, 0.f}, {10.f, 10.f}, 3, 10);

    brick.BallHitBrick();
    CHECK(brick.getHP() == 2);
    CHECK(brick.getFillColor() == sf::Color::Yellow);
    CHECK_FALSE(brick.isDestroyed());

    brick.BallHitBrick();
    CHECK(brick.getHP() == 1);
    CHECK(brick.getFillColor() == sf::Color::Red);
    CHECK_FALSE(brick.isDestroyed());
}

TEST_CASE("The brick is destroyed when hp reaches zero", "[brick]")
{
    Brick brick({0.f, 0.f}, {10.f, 10.f}, 1, 10);

    brick.BallHitBrick();

    CHECK(brick.getHP() == 0);
    CHECK(brick.isDestroyed());
    CHECK(brick.getFillColor() == sf::Color::Transparent);
}

TEST_CASE("Hitting a destroyed brick changes nothing", "[brick]")
{
    Brick brick({0.f, 0.f}, {10.f, 10.f}, 1, 10);
    brick.BallHitBrick();

    brick.BallHitBrick();
    brick.BallHitBrick();

    CHECK(brick.getHP() == 0);
    CHECK(brick.isDestroyed());
}

TEST_CASE("A brick created with 0 hp counts as destroyed", "[brick]")
{
    Brick brick({0.f, 0.f}, {10.f, 10.f}, 0, 0);

    CHECK(brick.isDestroyed());
}
