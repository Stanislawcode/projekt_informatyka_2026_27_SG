#ifndef WORLD_H
#define WORLD_H
#include <SFML/Graphics.hpp>
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "window.h"
#include "player.h"
enum class GameState {Serving, Playing, GameOver, Cleared};
class World{
    private:
    
    sf::Clock m_Dt;
    Paddle m_paddle;
    Ball m_ball;
    Window m_window;
    std::vector<Brick>m_bricks;
    GameState m_state;
    Player m_palyer;

    void beginLevel();
    void startLevel();
    void setBallOnPaddle();
    void handleBrickHit();
    void handleWalls();
    void MovePaddle();
    void handlePaddleHit();
    void removeDestroyedBricks();
    void restart();
    public:
    World(Paddle paddle, Ball ball, Player player, Window window, GameState state = GameState::Serving);
    
    void tick(float dt);
    void nextLevel();
    void launchBall();
    
    const Ball& ball() const{return m_ball;}
    const Paddle& paddle() const{return m_paddle;}
    const std::vector<Brick>& bricks() const {return m_bricks;}
    GameState state() const {return m_state;}
};

#endif