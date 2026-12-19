#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "player.h"

TEST_CASE("A default Player has 3 lives, no score and level 0", "[player]")
{
    Player player;

    CHECK(player.getLives() == 3);
    CHECK(player.getScore() == 0);
    CHECK(player.getLevel() == 0);
    CHECK_FALSE(player.GameOver());
}

TEST_CASE("Player rejects invalid constructor arguments", "[player]")
{
    CHECK_THROWS_AS(Player(0, 0, 0), std::invalid_argument);   // no lives
    CHECK_THROWS_AS(Player(-1, 0, 0), std::invalid_argument);
    CHECK_THROWS_AS(Player(3, -1, 0), std::invalid_argument);  // negative score
    CHECK_THROWS_AS(Player(3, 0, -1), std::invalid_argument);  // negative level
}

TEST_CASE("raiseScore adds up", "[player]")
{
    Player player;

    player.raiseScore(10);
    player.raiseScore(30);

    CHECK(player.getScore() == 40);
}

TEST_CASE("loseLife removes one life at a time", "[player]")
{
    Player player(3, 0, 0);

    player.loseLife();

    CHECK(player.getLives() == 2);
    CHECK_FALSE(player.GameOver());
}

TEST_CASE("Losing every life ends the game", "[player]")
{
    Player player(2, 0, 0);

    player.loseLife();
    CHECK_FALSE(player.GameOver());
    player.loseLife();

    CHECK(player.getLives() == 0);
    CHECK(player.GameOver());
}

TEST_CASE("Lives never go below zero", "[player]")
{
    Player player(1, 0, 0);

    player.loseLife();
    player.loseLife();
    player.loseLife();

    CHECK(player.getLives() == 0);
}

TEST_CASE("setLifes and setScore overwrite the values", "[player]")
{
    Player player;
    player.raiseScore(500);

    player.setLifes(1);
    player.setScore(42);

    CHECK(player.getLives() == 1);
    CHECK(player.getScore() == 42);
}
