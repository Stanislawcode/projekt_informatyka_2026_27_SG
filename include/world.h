#ifndef WORLD_H
#define WORLD_H
#include <SFML/Graphics.hpp>
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "window.h"

class World{
    private:
    sf::RenderWindow m_window;
    sf::Clock m_Dt;
    Paddle m_paddle;
    Ball m_ball;
    Window m_window;
    std::vector<Brick>m_bricks;
    //GameState m_state; <- for later


    void run();
    void processEvent();
    void update(float dt);
    void render();
    void setBallOnPaddle();
    void handleBrickHit();
    void handleWalls();
    void MovePaddle();
    void handlePaddleHit();
    public:
    World(Paddle paddle, Ball ball,Window window);
    
    void tick(float dt);
    
    
    const Ball& ball() const{return m_ball;}
    const Paddle& paddle() const{return m_paddle;}
    const std::vector<Brick>& bricks() const {return m_bricks;}
};

#endif