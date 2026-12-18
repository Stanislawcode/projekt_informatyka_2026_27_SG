#ifndef WORLD_H
#define WORLD_H
#include <SFML/Graphics.hpp>
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "window.h"
#include "player.h"
#include "gameState.h"

// phase switch used to change the state of the arkanoid part of the game
// it is named Phase instead of State to not create confusion and possible errors down the line
enum class Phase
{
    Serving,
    Playing,
    GameOver,
    Cleared
};

// this class handles game events and is main hub for game actions
class World
{
private:
    sf::Clock m_Dt;
    Paddle m_paddle;
    Ball m_ball;
    Window m_window;
    std::vector<Brick> m_bricks;
    Phase m_phase;
    Player m_player;

    // used to carry over changed ball speed to next levels
    // changing ball speed is only difficulty here
    static constexpr float BASE_BALL_SPEED = 100.f;
    float m_ball_speed = BASE_BALL_SPEED;

    void beginLevel();
    void startLevel();
    void restart();

    void setBallOnPaddle();
    void handleWalls();
    void MovePaddle();
    void handlePaddleHit();

    void handleBrickHit();
    void removeDestroyedBricks();
    sf::Vector2f brickSize() const;

public:
    World(Paddle paddle, Ball ball, Player player, Window window, Phase phase = Phase::Serving);

    void tick(float dt);
    void launchBall();

    const Ball &ball() const { return m_ball; }
    const Paddle &paddle() const { return m_paddle; }
    const Player &player() const { return m_player; }
    const std::vector<Brick> &bricks() const { return m_bricks; }
    Phase state() const { return m_phase; }

    // saving functions
    GameState snapshot() const;
    bool savetofile() const;
    bool loadFromFile(const std::string &filename);
};

#endif