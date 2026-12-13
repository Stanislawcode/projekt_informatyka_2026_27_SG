#include "world.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <algorithm>

World::World(Paddle paddle, Ball ball, Window window, GameState state) : m_ball(ball),
                                                                         m_paddle(paddle),
                                                                         m_window(window),
                                                                         m_state(state)
{
    const int COLS = 6, ROWS = 7;
    const float BH = 25.f;
    const float BW = (window.getSize().x - (COLS - 1) * 4.f) / COLS;

    for (int y = 0; y < ROWS; y++)
    {
        int hp = (y == 0) ? 3 : (y <= 3) ? 2
                                         : 1;
        for (int x = 0; x < COLS; x++)
            m_bricks.emplace_back(sf::Vector2f(x * (BW + 4.f), y * BH + 25.f),
                                  sf::Vector2f(BW, BH), hp);
    }
};
void World::beginLevel(){
    if(m_state != GameState::GameOver) return;
    setBallOnPaddle();
}
void World::handleWalls()
{
    m_ball.WallCollision(m_window.getSize());

    if (m_ball.getY() + m_ball.getRadius() >= m_window.getSize().y)
    {
        std::cout << "miss! koniec gry\n";
        m_state = GameState::GameOver;
        // koniec gry funkcja jak zrobie (niedługo)
    }
}
void World::handleBrickHit()
{
    for (Brick &block : m_bricks)
    {
        if (block.isDestroyed())
            continue;
        float width = block.getSize().x;
        float height = block.getSize().y;
        float center_x = block.getPosition().x + block.getSize().x / 2.f;
        float center_y = block.getPosition().y + block.getSize().y / 2.f;
        float dx = m_ball.getX() - center_x;
        float dy = m_ball.getY() - center_y;

        if (std::abs(dx) >= width / 2.f + m_ball.getRadius() || std::abs(dy) >= height / 2.f + m_ball.getRadius())
            continue;
        if (std::abs(dx) / (width / 2.f + m_ball.getRadius()) > std::abs(dy) / (height / 2.f + m_ball.getRadius()))
        {
            if (dx < 0)
                m_ball.goLeft();
            else
                m_ball.goRight();
        }
        else
        {
            if (dy < 0)
                m_ball.goUp();
            else
                m_ball.goDown();
        }
        block.BallHitBrick();
        break;
    }
}

void World::setBallOnPaddle()
{
    sf::Vector2f ballspawn(m_paddle.getX() + m_paddle.getWidth() / 2, (m_paddle.getY() - m_paddle.getHeight() / 2) - m_ball.getRadius());
    m_ball = Ball(ballspawn, {0.f, 0.f}, m_ball.getRadius());
}
void World::MovePaddle()
{

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        m_paddle.moveRight();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        m_paddle.moveLeft();
    m_paddle.clampToBounds(m_window.getSize());
}
void World::handlePaddleHit()
{
    float ballTop = m_ball.getY() - m_ball.getRadius();
    float ballBottom = m_ball.getY() + m_ball.getRadius();
    float ballRight = m_ball.getX() + m_ball.getRadius();
    float ballLeft = m_ball.getX() - m_ball.getRadius();

    if (ballRight > m_paddle.getX() &&
        ballLeft < m_paddle.getX() + m_paddle.getWidth() &&
        ballBottom > m_paddle.getY() &&
        ballTop < m_paddle.getY() + m_paddle.getHeight())
    {
        m_ball.goUp();
        m_ball.setY(m_paddle.getY() - m_ball.getRadius());
        std::cout << "Ball hit paddle" << "\n";
    }
}
void World::launchBall()
{
    if (m_state != GameState::Serving)return;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        sf::Vector2f ballspeed(100, -100);
        m_ball.setVelocity(ballspeed);
        m_state = GameState::Playing;
    }
}
void World::tick(float dt)
{
    if (m_state == GameState::Serving)
    {
        setBallOnPaddle();
    }

    m_ball.update_ball_position(dt);
    handleWalls();
    launchBall();
    MovePaddle();
    if (m_state != GameState::Playing)return;
    handleBrickHit();
    handlePaddleHit();
}