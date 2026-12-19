#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <stdexcept>
#include "ball.h"

using Catch::Approx;

TEST_CASE("Ball stores its starting position, velocity and radius", "[ball]")
{
    Ball ball({10.f, 20.f}, {100.f, -50.f}, 5.f);

    CHECK(ball.getX() == Approx(10.f));
    CHECK(ball.getY() == Approx(20.f));
    CHECK(ball.getVelocity().x == Approx(100.f));
    CHECK(ball.getVelocity().y == Approx(-50.f));
    CHECK(ball.getRadius() == Approx(5.f));
}

TEST_CASE("Ball rejects a radius that is not positive", "[ball]")
{
    CHECK_THROWS_AS(Ball({0.f, 0.f}, {0.f, 0.f}, 0.f), std::invalid_argument);
    CHECK_THROWS_AS(Ball({0.f, 0.f}, {0.f, 0.f}, -3.f), std::invalid_argument);
}

TEST_CASE("Ball moves by velocity * time", "[ball]")
{
    Ball ball({10.f, 20.f}, {100.f, -50.f}, 5.f);

    ball.update_ball_position(0.5f);

    CHECK(ball.getX() == Approx(60.f));
    CHECK(ball.getY() == Approx(-5.f));
}

TEST_CASE("Ball does not move when no time has passed", "[ball]")
{
    Ball ball({10.f, 20.f}, {100.f, 100.f}, 5.f);

    ball.update_ball_position(0.f);

    CHECK(ball.getX() == Approx(10.f));
    CHECK(ball.getY() == Approx(20.f));
}

TEST_CASE("goLeft/goRight/goUp/goDown set the direction and keep the speed", "[ball]")
{
    Ball ball({0.f, 0.f}, {100.f, -80.f}, 5.f);

    SECTION("goLeft makes x negative")
    {
        ball.goLeft();
        CHECK(ball.getVelocity().x == Approx(-100.f));
        CHECK(ball.getVelocity().y == Approx(-80.f));
    }
    SECTION("goRight makes x positive, also when it was negative")
    {
        ball.goLeft();
        ball.goRight();
        CHECK(ball.getVelocity().x == Approx(100.f));
    }
    SECTION("goUp makes y negative")
    {
        ball.goDown();
        ball.goUp();
        CHECK(ball.getVelocity().y == Approx(-80.f));
    }
    SECTION("goDown makes y positive")
    {
        ball.goDown();
        CHECK(ball.getVelocity().y == Approx(80.f));
        CHECK(ball.getVelocity().x == Approx(100.f));
    }
}

TEST_CASE("Calling a direction function twice does not flip the ball back", "[ball]")
{
    Ball ball({0.f, 0.f}, {100.f, 100.f}, 5.f);

    ball.goLeft();
    ball.goLeft();

    CHECK(ball.getVelocity().x == Approx(-100.f));
}

TEST_CASE("setVelocity replaces the velocity", "[ball]")
{
    Ball ball({0.f, 0.f}, {1.f, 1.f}, 5.f);

    ball.setVelocity({30.f, -40.f});

    CHECK(ball.getVelocity().x == Approx(30.f));
    CHECK(ball.getVelocity().y == Approx(-40.f));
}

TEST_CASE("reset sets position and velocity together", "[ball]")
{
    Ball ball({0.f, 0.f}, {1.f, 1.f}, 5.f);

    ball.reset({200.f, 300.f}, {-10.f, 20.f});

    CHECK(ball.getX() == Approx(200.f));
    CHECK(ball.getY() == Approx(300.f));
    CHECK(ball.getVelocity().x == Approx(-10.f));
    CHECK(ball.getVelocity().y == Approx(20.f));
}

TEST_CASE("setX and setY change only their own axis", "[ball]")
{
    Ball ball({10.f, 20.f}, {0.f, 0.f}, 5.f);

    ball.setX(77.f);
    CHECK(ball.getX() == Approx(77.f));
    CHECK(ball.getY() == Approx(20.f));

    ball.setY(88.f);
    CHECK(ball.getX() == Approx(77.f));
    CHECK(ball.getY() == Approx(88.f));
}

TEST_CASE("WallCollision reverses the direction only at the wall that is touched", "[ball][walls]")
{
    const sf::Vector2f window(800.f, 600.f);
    // radius 10, so the ball touches a wall when its centre is 10 px away from it

    SECTION("nothing happens in the middle of the window")
    {
        Ball ball({400.f, 300.f}, {100.f, 50.f}, 10.f);
        ball.WallCollision(window);
        CHECK(ball.getVelocity().x == Approx(100.f));
        CHECK(ball.getVelocity().y == Approx(50.f));
    }
    SECTION("right wall flips x only")
    {
        Ball ball({795.f, 300.f}, {100.f, 50.f}, 10.f);
        ball.WallCollision(window);
        CHECK(ball.getVelocity().x == Approx(-100.f));
        CHECK(ball.getVelocity().y == Approx(50.f));
    }
    SECTION("left wall flips x only")
    {
        Ball ball({5.f, 300.f}, {-100.f, 50.f}, 10.f);
        ball.WallCollision(window);
        CHECK(ball.getVelocity().x == Approx(100.f));
        CHECK(ball.getVelocity().y == Approx(50.f));
    }
    SECTION("top wall flips y only")
    {
        Ball ball({400.f, 5.f}, {100.f, -50.f}, 10.f);
        ball.WallCollision(window);
        CHECK(ball.getVelocity().x == Approx(100.f));
        CHECK(ball.getVelocity().y == Approx(50.f));
    }
    SECTION("bottom wall flips y only")
    {
        Ball ball({400.f, 595.f}, {100.f, 50.f}, 10.f);
        ball.WallCollision(window);
        CHECK(ball.getVelocity().x == Approx(100.f));
        CHECK(ball.getVelocity().y == Approx(-50.f));
    }
    SECTION("a ball exactly touching the wall counts as a hit")
    {
        Ball ball({790.f, 300.f}, {100.f, 0.f}, 10.f);
        ball.WallCollision(window);
        CHECK(ball.getVelocity().x == Approx(-100.f));
    }
}
