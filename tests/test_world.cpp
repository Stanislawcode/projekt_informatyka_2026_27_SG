#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <algorithm>
#include <filesystem>
#include "test_helpers.h"

using Catch::Approx;

// Most tests below put the world into the Playing phase by loading a small save file,
// then call tick() with a tiny time step so the ball hardly moves and every outcome is predictable.
// Playing-phase tests assume that no keyboard key is held down while they run.

namespace
{
    const float DT = 0.001f;
}

// ---------------------------------------------------------------- a new world

TEST_CASE("A new world starts in the Serving phase", "[world]")
{
    World world = makeWorld();

    CHECK(world.state() == Phase::Serving);
}

TEST_CASE("A new world has 6 columns x 8 rows of bricks", "[world][level]")
{
    World world = makeWorld();

    CHECK(world.bricks().size() == 48);
}

TEST_CASE("Bricks fill the window width and use the right size", "[world][level]")
{
    World world = makeWorld();
    const Brick &first = world.bricks().front();

    // (800 - 5 gaps * 4 px) / 6 columns = 130
    CHECK(first.getSize().x == Approx(130.f));
    CHECK(first.getSize().y == Approx(25.f));
    CHECK(first.getPosition().x == Approx(0.f));
    CHECK(first.getPosition().y == Approx(25.f));

    const Brick &lastInFirstRow = world.bricks()[5];
    CHECK(lastInFirstRow.getPosition().x + lastInFirstRow.getSize().x == Approx(800.f));
}

TEST_CASE("The top row has 3 hp, the next three rows 2 hp, the rest 1 hp", "[world][level]")
{
    World world = makeWorld();

    int hp3 = 0, hp2 = 0, hp1 = 0;
    for (const Brick &b : world.bricks())
    {
        if (b.getHP() == 3)
            ++hp3;
        if (b.getHP() == 2)
            ++hp2;
        if (b.getHP() == 1)
            ++hp1;
        CHECK(b.getPoints() == 10 * b.getHP()); // points are worth 10 per hp
    }

    CHECK(hp3 == 6);
    CHECK(hp2 == 18);
    CHECK(hp1 == 24);
}

TEST_CASE("A serving ball sits above the middle of the paddle", "[world]")
{
    World world = makeWorld();

    const float paddleCentre = world.paddle().getX() + world.paddle().getWidth() / 2.f;
    CHECK(world.ball().getX() == Approx(paddleCentre));
    CHECK(world.ball().getY() + world.ball().getRadius() <= world.paddle().getY());
}

TEST_CASE("While serving, the ball stays glued to the paddle", "[world]")
{
    World world = makeWorld();

    world.tick(0.5f);

    const float paddleCentre = world.paddle().getX() + world.paddle().getWidth() / 2.f;
    CHECK(world.ball().getX() == Approx(paddleCentre));
    CHECK(world.ball().getVelocity().x == Approx(0.f));
    CHECK(world.ball().getVelocity().y == Approx(0.f));
    CHECK(world.state() == Phase::Serving);
}

TEST_CASE("snapshot reflects the world", "[world][save]")
{
    World world = makeWorld();

    GameState state = world.snapshot();

    CHECK(state.getBlocks().size() == 48);
    CHECK(state.getPaddlePosition().x == Approx(320.f));
    CHECK(state.getPaddlePosition().y == Approx(500.f));
    CHECK(state.getPlyerLives() == 3);
    CHECK(state.getPlayerPoints() == 0);
}

// loading from file tests

TEST_CASE("loadFromFile restores paddle, player and bricks", "[world][save]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_load.txt");
    file.write(makeSave({111.f, 500.f}, {200.f, 300.f}, {50.f, -50.f}, 2, 70,
                        {{0.f, 25.f, 2, 20}, {200.f, 25.f, 1, 10}}));

    REQUIRE(world.loadFromFile(file.str()));

    CHECK(world.paddle().getX() == Approx(111.f));
    CHECK(world.player().getLives() == 2);
    CHECK(world.player().getScore() == 70);
    CHECK(world.ball().getX() == Approx(200.f));
    CHECK(world.ball().getY() == Approx(300.f));
    REQUIRE(world.bricks().size() == 2);
    CHECK(world.bricks()[0].getHP() == 2);
    CHECK(world.bricks()[0].getSize().x == Approx(130.f)); // size is rebuilt, not stored in the file
}

TEST_CASE("A saved ball that is moving resumes in the Playing phase", "[world][save]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_playing.txt");

    REQUIRE(loadPlaying(world, file, {200.f, 300.f}, {50.f, -50.f}));

    CHECK(world.state() == Phase::Playing);
}

TEST_CASE("A saved ball that is standing still resumes in the Serving phase", "[world][save]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_serving.txt");

    REQUIRE(loadPlaying(world, file, {200.f, 300.f}, {0.f, 0.f}));

    CHECK(world.state() == Phase::Serving);
}

TEST_CASE("A failed load leaves the world untouched", "[world][save]")
{
    World world = makeWorld();

    SECTION("missing file")
    {
        CHECK_FALSE(world.loadFromFile("/this/file/does/not/exist.txt"));
    }
    SECTION("corrupted file")
    {
        TempFile file("arkanoid_test_world_corrupt.txt");
        file.write("this is not a save file\n");
        CHECK_FALSE(world.loadFromFile(file.str()));
    }

    CHECK(world.bricks().size() == 48);
    CHECK(world.paddle().getX() == Approx(320.f));
    CHECK(world.player().getLives() == 3);
    CHECK(world.state() == Phase::Serving);
}

TEST_CASE("savetofile followed by loadFromFile restores the same world", "[world][save]")
{
    // savetofile() always writes "zapis.txt" in the current folder,
    // so the test works in a scratch folder and never touches a real save game
    ScopedCwd scratch(std::filesystem::temp_directory_path() / "arkanoid_test_scratch");

    World source = makeWorld();
    TempFile file("arkanoid_test_world_source.txt");
    REQUIRE(loadPlaying(source, file, {200.f, 300.f}, {50.f, -50.f}, 2, 90,
                        {{0.f, 25.f, 2, 20}, {200.f, 25.f, 1, 10}}));

    REQUIRE(source.savetofile());
    REQUIRE(std::filesystem::exists("zapis.txt"));

    World restored = makeWorld();
    REQUIRE(restored.loadFromFile("zapis.txt"));
    std::filesystem::remove("zapis.txt");

    CHECK(restored.player().getLives() == 2);
    CHECK(restored.player().getScore() == 90);
    CHECK(restored.ball().getX() == Approx(200.f));
    CHECK(restored.ball().getVelocity().y == Approx(-50.f));
    CHECK(restored.bricks().size() == 2);
    CHECK(restored.state() == Phase::Playing);
}

//  test playing state: ball movement and wall handling

TEST_CASE("A playing ball moves by velocity * time", "[world][playing]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_move.txt");
    REQUIRE(loadPlaying(world, file, {400.f, 300.f}, {100.f, -100.f}));

    world.tick(0.1f);

    CHECK(world.ball().getX() == Approx(410.f));
    CHECK(world.ball().getY() == Approx(290.f));
}

TEST_CASE("The ball bounces off the side and top walls", "[world][playing][walls]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_walls.txt");

    SECTION("right wall")
    {
        REQUIRE(loadPlaying(world, file, {795.f, 300.f}, {100.f, 0.f}));
        world.tick(DT);
        CHECK(world.ball().getVelocity().x < 0.f);
        CHECK(world.ball().getX() + world.ball().getRadius() <= 800.f + 0.01f); // pushed back inside
    }
    SECTION("left wall")
    {
        REQUIRE(loadPlaying(world, file, {5.f, 300.f}, {-100.f, 0.f}));
        world.tick(DT);
        CHECK(world.ball().getVelocity().x > 0.f);
        CHECK(world.ball().getX() - world.ball().getRadius() >= -0.01f);
    }
    SECTION("top wall")
    {
        REQUIRE(loadPlaying(world, file, {400.f, 10.05f}, {0.f, -100.f}));
        world.tick(DT);
        CHECK(world.ball().getVelocity().y > 0.f);
        CHECK(world.ball().getY() - world.ball().getRadius() >= -0.01f);
    }
}

// test playing state: paddle movment and paddle-ball interactions

TEST_CASE("The ball bounces upward off the paddle", "[world][playing][paddle]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_paddle.txt");
    REQUIRE(loadPlaying(world, file, {370.f, 490.f}, {0.f, 100.f})); // just above the paddle, falling

    world.tick(0.01f);

    CHECK(world.ball().getVelocity().y < 0.f);
    CHECK(world.ball().getY() + world.ball().getRadius() <= world.paddle().getY() + 0.01f);
}

// test playing state: bricks: creation, interaction, and deletion
// brick used below: x 0..130, y 25..50 (centre 65, 37.5), ball radius 10

TEST_CASE("Hitting a brick from below damages it and sends the ball back down", "[world][playing][bricks]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_brick_hit.txt");
    REQUIRE(loadPlaying(world, file, {65.f, 60.f}, {0.f, -100.f}, 3, 0,
                        {{0.f, 25.f, 2, 20}, {600.f, 25.f, 1, 10}}));

    world.tick(DT);

    CHECK(world.bricks()[0].getHP() == 1);
    CHECK(world.ball().getVelocity().y > 0.f);
    CHECK(world.player().getScore() == 0); // not destroyed yet, so no points
}

TEST_CASE("Hitting the side of a brick reverses the ball horizontally", "[world][playing][bricks]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_brick_side.txt");
    REQUIRE(loadPlaying(world, file, {138.f, 37.5f}, {-100.f, 0.f}, 3, 0,
                        {{0.f, 25.f, 2, 20}, {600.f, 25.f, 1, 10}}));

    world.tick(DT);

    CHECK(world.bricks()[0].getHP() == 1);
    CHECK(world.ball().getVelocity().x > 0.f);
}

TEST_CASE("Destroying a brick gives points, removes it and speeds the ball up", "[world][playing][bricks]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_brick_destroy.txt");
    REQUIRE(loadPlaying(world, file, {65.f, 60.f}, {0.f, -100.f}, 3, 0,
                        {{0.f, 25.f, 1, 10}, {600.f, 25.f, 1, 10}}));

    world.tick(DT);

    CHECK(world.bricks().size() == 1); // the destroyed brick was removed
    CHECK(world.player().getScore() == 10);
    CHECK(world.ball().getVelocity().y == Approx(102.f)); // base speed 100 + 2 per destroyed brick
}

TEST_CASE("A ball far from every brick damages nothing", "[world][playing][bricks]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_brick_miss.txt");
    REQUIRE(loadPlaying(world, file, {400.f, 300.f}, {100.f, -100.f}, 3, 0,
                        {{0.f, 25.f, 2, 20}}));

    world.tick(DT);

    CHECK(world.bricks()[0].getHP() == 2);
    CHECK(world.player().getScore() == 0);
}

TEST_CASE("Clearing the last brick starts the next level and keeps the score", "[world][playing][level]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_cleared.txt");
    REQUIRE(loadPlaying(world, file, {65.f, 60.f}, {0.f, -100.f}, 3, 0,
                        {{0.f, 25.f, 1, 10}}));

    world.tick(DT);

    CHECK(world.bricks().size() == 48);     // a full new board
    CHECK(world.player().getScore() == 10); // score carries over
    CHECK(world.player().getLives() == 3);  // lives carry over
    CHECK(world.state() == Phase::Serving); // ball is back on the paddle
}

// playing: losing

TEST_CASE("Missing the ball costs one life and returns to Serving", "[world][playing][lives]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_miss.txt");
    REQUIRE(loadPlaying(world, file, {400.f, 595.f}, {0.f, 100.f}, 3, 40));

    world.tick(0.01f);

    CHECK(world.player().getLives() == 2);
    CHECK(world.player().getScore() == 40);
    CHECK(world.state() == Phase::Serving);
}

TEST_CASE("Missing the ball on the last life ends the game and resets the player", "[world][playing][lives]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_lastlife.txt");
    REQUIRE(loadPlaying(world, file, {400.f, 595.f}, {0.f, 100.f}, 1, 50));

    world.tick(0.01f);

    // game over, and a restart straight away: fresh lives and score
    CHECK(world.player().getLives() == 3);
    CHECK(world.player().getScore() == 0);
    CHECK(world.state() == Phase::Serving);
}

TEST_CASE("Restarting after game over gives exactly one new board", "[world][playing][lives]")
{
    World world = makeWorld();
    TempFile file("arkanoid_test_world_restart.txt");
    REQUIRE(loadPlaying(world, file, {400.f, 595.f}, {0.f, 100.f}, 0, 50)); 

    world.tick(0.01f);

    CHECK(world.bricks().size() == 48); // the old bricks must not stay behind
    CHECK(world.player().getLives() == 3);
    CHECK(world.state() == Phase::Serving);
}
