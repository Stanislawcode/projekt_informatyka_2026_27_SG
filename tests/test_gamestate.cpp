#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <vector>
#include "gamestate.h"
#include "test_helpers.h"

using Catch::Approx;

namespace
{
    // The objects a snapshot is taken from, with easy-to-recognise values.
    struct Scene
    {
        Paddle paddle{{100.f, 200.f}, {80.f, 15.f}, 5.f};
        Ball ball{{50.f, 60.f}, {30.f, -40.f}, 8.f};
        Player player{2, 120, 0};
        std::vector<Brick> bricks;

        Scene()
        {
            bricks.emplace_back(sf::Vector2f(0.f, 0.f), sf::Vector2f(50.f, 20.f), 2, 20);
            bricks.emplace_back(sf::Vector2f(10.f, 20.f), sf::Vector2f(50.f, 20.f), 3, 30);
        }
    };

    GameState capturedScene(const Scene &s)
    {
        GameState state;
        state.capture(s.paddle, s.ball, s.bricks, s.player);
        return state;
    }
}

TEST_CASE("capture copies the paddle, ball, player and every brick", "[gamestate]")
{
    Scene scene;

    GameState state = capturedScene(scene);

    CHECK(state.getPaddlePosition().x == Approx(100.f));
    CHECK(state.getPaddlePosition().y == Approx(200.f));
    CHECK(state.getBallPosition().x == Approx(50.f));
    CHECK(state.getBallPosition().y == Approx(60.f));
    CHECK(state.getBallVelocity().x == Approx(30.f));
    CHECK(state.getBallVelocity().y == Approx(-40.f));
    CHECK(state.getPlyerLives() == 2);
    CHECK(state.getPlayerPoints() == 120);

    REQUIRE(state.getBlocks().size() == 2);
    CHECK(state.getBlocks()[0].x == Approx(0.f));
    CHECK(state.getBlocks()[0].hp == 2);
    CHECK(state.getBlocks()[0].points == 20);
    CHECK(state.getBlocks()[1].x == Approx(10.f));
    CHECK(state.getBlocks()[1].y == Approx(20.f));
    CHECK(state.getBlocks()[1].hp == 3);
    CHECK(state.getBlocks()[1].points == 30);
}

TEST_CASE("capture records the current hp of a damaged brick", "[gamestate]")
{
    Scene scene;
    scene.bricks[1].BallHitBrick();   // hp 3 -> 2

    GameState state = capturedScene(scene);

    CHECK(state.getBlocks()[1].hp == 2);
}

TEST_CASE("capturing again replaces the old snapshot instead of adding to it", "[gamestate]")
{
    Scene scene;
    GameState state = capturedScene(scene);
    REQUIRE(state.getBlocks().size() == 2);

    scene.bricks.pop_back();
    state.capture(scene.paddle, scene.ball, scene.bricks, scene.player);

    CHECK(state.getBlocks().size() == 1);
}

TEST_CASE("saveToFile writes the documented text format", "[gamestate][file]")
{
    Scene scene;
    GameState state = capturedScene(scene);
    TempFile file("arkanoid_test_gamestate_format.txt");

    REQUIRE(state.saveToFile(file.str()));

    CHECK(file.read() ==
          "PADDLE 100 200\n"
          "BALL 50 60 30 -40\n"
          "PLAYERHP 2\n"
          "SCORE 120\n"
          "BLOCKS_COUNT 2\n"
          "0 0 2 20\n"
          "10 20 3 30\n");
}

TEST_CASE("saveToFile reports failure when the file cannot be created", "[gamestate][file]")
{
    Scene scene;
    GameState state = capturedScene(scene);

    CHECK_FALSE(state.saveToFile("/this/folder/does/not/exist/save.txt"));
}

TEST_CASE("A saved snapshot loads back with identical values", "[gamestate][file]")
{
    Scene scene;
    GameState original = capturedScene(scene);
    TempFile file("arkanoid_test_gamestate_roundtrip.txt");
    REQUIRE(original.saveToFile(file.str()));

    GameState loaded;
    REQUIRE(loaded.loadFromFile(file.str()));

    CHECK(loaded.getPaddlePosition().x == Approx(original.getPaddlePosition().x));
    CHECK(loaded.getPaddlePosition().y == Approx(original.getPaddlePosition().y));
    CHECK(loaded.getBallPosition().x == Approx(original.getBallPosition().x));
    CHECK(loaded.getBallPosition().y == Approx(original.getBallPosition().y));
    CHECK(loaded.getBallVelocity().x == Approx(original.getBallVelocity().x));
    CHECK(loaded.getBallVelocity().y == Approx(original.getBallVelocity().y));
    CHECK(loaded.getPlyerLives() == original.getPlyerLives());
    CHECK(loaded.getPlayerPoints() == original.getPlayerPoints());

    REQUIRE(loaded.getBlocks().size() == original.getBlocks().size());
    for (std::size_t i = 0; i < loaded.getBlocks().size(); ++i)
    {
        CHECK(loaded.getBlocks()[i].x == Approx(original.getBlocks()[i].x));
        CHECK(loaded.getBlocks()[i].y == Approx(original.getBlocks()[i].y));
        CHECK(loaded.getBlocks()[i].hp == original.getBlocks()[i].hp);
        CHECK(loaded.getBlocks()[i].points == original.getBlocks()[i].points);
    }
}

TEST_CASE("A save with no bricks round-trips too", "[gamestate][file]")
{
    Scene scene;
    scene.bricks.clear();
    GameState original = capturedScene(scene);
    TempFile file("arkanoid_test_gamestate_nobricks.txt");
    REQUIRE(original.saveToFile(file.str()));

    GameState loaded;
    REQUIRE(loaded.loadFromFile(file.str()));

    CHECK(loaded.getBlocks().empty());
}

TEST_CASE("loadFromFile fails when the file does not exist", "[gamestate][file]")
{
    GameState state;

    CHECK_FALSE(state.loadFromFile("/this/file/does/not/exist.txt"));
}

TEST_CASE("loadFromFile rejects a file with a wrong label", "[gamestate][file]")
{
    TempFile file("arkanoid_test_gamestate_badlabel.txt");
    file.write("PADLE 1 2\n"
               "BALL 1 2 3 4\n"
               "PLAYERHP 3\n"
               "SCORE 0\n"
               "BLOCKS_COUNT 0\n");

    GameState state;
    CHECK_FALSE(state.loadFromFile(file.str()));
}

TEST_CASE("loadFromFile rejects a file that is cut short", "[gamestate][file]")
{
    TempFile file("arkanoid_test_gamestate_truncated.txt");
    file.write("PADDLE 1 2\n"
               "BALL 1 2 3 4\n"
               "PLAYERHP 3\n"
               "SCORE 0\n"
               "BLOCKS_COUNT 3\n"
               "0 0 1 10\n"
               "5 5 1 10\n");   // the third brick is missing

    GameState state;
    CHECK_FALSE(state.loadFromFile(file.str()));
}

TEST_CASE("loadFromFile rejects an empty file", "[gamestate][file]")
{
    TempFile file("arkanoid_test_gamestate_empty.txt");
    file.write("");

    GameState state;
    CHECK_FALSE(state.loadFromFile(file.str()));
}

TEST_CASE("A failed load leaves the previously loaded data untouched", "[gamestate][file]")
{
    Scene scene;
    GameState state = capturedScene(scene);

    TempFile broken("arkanoid_test_gamestate_broken.txt");
    broken.write("PADDLE 999 999\n"
                 "BALL 1 2 3 4\n"
                 "PLAYERHP 1\n"
                 "SCORE 1\n"
                 "BLOCKS_COUNT 2\n"
                 "0 0 1 10\n");   // one brick short

    REQUIRE_FALSE(state.loadFromFile(broken.str()));

    CHECK(state.getPaddlePosition().x == Approx(100.f));
    CHECK(state.getPlyerLives() == 2);
    CHECK(state.getBlocks().size() == 2);
}

TEST_CASE("apply writes the snapshot into the real game objects", "[gamestate][apply]")
{
    Scene scene;
    GameState state = capturedScene(scene);

    // objects in a different condition than the snapshot
    Paddle paddle({0.f, 0.f}, {80.f, 15.f}, 5.f);
    Ball ball({1.f, 1.f}, {0.f, 0.f}, 8.f);
    Player player(3, 0, 0);
    std::vector<Brick> bricks;
    bricks.emplace_back(sf::Vector2f(300.f, 300.f), sf::Vector2f(5.f, 5.f), 1, 1);   // must disappear

    state.apply(paddle, ball, bricks, {50.f, 20.f}, player);

    CHECK(paddle.getX() == Approx(100.f));
    CHECK(paddle.getY() == Approx(200.f));
    CHECK(ball.getX() == Approx(50.f));
    CHECK(ball.getY() == Approx(60.f));
    CHECK(ball.getVelocity().x == Approx(30.f));
    CHECK(ball.getVelocity().y == Approx(-40.f));
    CHECK(player.getLives() == 2);
    CHECK(player.getScore() == 120);

    REQUIRE(bricks.size() == 2);   // the old brick is gone, two rebuilt ones are there
    CHECK(bricks[0].getPosition().x == Approx(0.f));
    CHECK(bricks[0].getHP() == 2);
    CHECK(bricks[0].getPoints() == 20);
    CHECK(bricks[1].getPosition().x == Approx(10.f));
    CHECK(bricks[1].getPosition().y == Approx(20.f));
    CHECK(bricks[1].getHP() == 3);
    CHECK(bricks[1].getPoints() == 30);
    CHECK(bricks[1].getSize().x == Approx(50.f));
    CHECK(bricks[1].getSize().y == Approx(20.f));
}
