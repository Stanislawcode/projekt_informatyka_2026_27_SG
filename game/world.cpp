#include "world.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>

World::World(Paddle paddle, Ball ball,Player player, Window window, Phase phase) : 
m_ball(ball),
m_paddle(paddle),
m_window(window),
m_phase(phase),
m_player(player)
{
    if (m_phase == Phase::Serving) beginLevel();
};
//calculates the size of the bricks according to given parameters
sf::Vector2f World::brickSize() const
{
    const int COLS = 6;
    const float BH = 25.f;
    const float BW = (m_window.getSize().x - (COLS - 1) * 4.f) / COLS;
    return {BW, BH};
}
//creates bricks and sets phase to serving
void World::beginLevel(){
    const int COLS = 6, ROWS = 8;
    const float BH = brickSize().y;
    const float BW = brickSize().x;
    m_bricks.clear();
    for (int y = 0; y < ROWS; y++)
    {
        int hp = 1;
        if (y == 0)
            hp = 3;
        if (y >= 1)
            hp = 2;
        if (y >= 4)
            hp = 1;
        for (int x = 0; x < COLS; x++)
            m_bricks.emplace_back(sf::Vector2f(x * (BW + 4.f), y * BH + 25.f), sf::Vector2f(BW, BH), hp, 10*hp);
    }
    m_phase = Phase::Serving;
    setBallOnPaddle();

}
//starts a level
void World::startLevel(){
    if (m_phase != Phase::Cleared)return;
    m_ball.setVelocity(m_ball.getVelocity());
    beginLevel();
}
void World::restart(){
    if(m_phase != Phase::GameOver)return;
    m_ball_speed = BASE_BALL_SPEED;
    m_player.setLifes(3);
    m_player.setScore(0);
    beginLevel();
}
//interaction of ball and walls
void World::handleWalls()
{
    m_ball.WallCollision(m_window.getSize());
    if (m_ball.getX()+m_ball.getRadius() >= m_window.getSize().x) m_ball.setX(m_window.getSize().x-m_ball.getRadius());
    if (m_ball.getX()-m_ball.getRadius() <= 0) m_ball.setX(0.f + m_ball.getRadius());
    if (m_ball.getY()-m_ball.getRadius() <= 0) m_ball.setY(0.f + m_ball.getRadius());

    
    if (m_ball.getY() + m_ball.getRadius() >= m_window.getSize().y)
    {
        std::cout << "miss! koniec gry\n";
        
        if(m_player.getLives()<=0)
        m_phase = Phase::GameOver;
        else{
        m_player.loseLife();
        m_phase = Phase::Serving;
        }
    }
}
//monstrous function used to handle interactions between ball and bricks, sets direction, new speed after destroying a brick, and gives points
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

        //when a block is destroyed raise player score and make the ball a little faster
        if(block.isDestroyed()){
            m_player.raiseScore(block.getPoints());
            m_ball_speed += 2.f;
            sf::Vector2f v = m_ball.getVelocity();
            m_ball.setVelocity({v.x<0? -m_ball_speed : m_ball_speed,   //a fancy, short way of doing if else statments
                                v.y<0? -m_ball_speed : m_ball_speed});
        } 
        break;
    }
}
//deletes dead bricks to save memory and later to chceck when to start a new level
void World::removeDestroyedBricks(){
    m_bricks.erase(
        std::remove_if(m_bricks.begin(), m_bricks.end(),
                       [](const Brick& block){ return block.isDestroyed(); }),
        m_bricks.end());
}
//sets ball on paddle, and glues it position to paddle center
void World::setBallOnPaddle()
{
    sf::Vector2f ballspawn(m_paddle.getX() + m_paddle.getWidth() / 2, (m_paddle.getY() - m_paddle.getHeight() / 2) - m_ball.getRadius());
    m_ball = Ball(ballspawn, {0.f, 0.f}, m_ball.getRadius());
}

//This function is handling moving paddle and clamping it to app bounds
void World::MovePaddle()
{

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        m_paddle.moveRight();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        m_paddle.moveLeft();
    m_paddle.clampToBounds(m_window.getSize());
}
//handler of the interaction between ball and paddle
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
//launching ball after pressing -space-
void World::launchBall()
{
    if (m_phase != Phase::Serving)return;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        m_ball.setVelocity({m_ball_speed, -m_ball_speed});
        m_phase = Phase::Playing;
    }
}
//letting the world move according to dt
void World::tick(float dt)
{
    if (m_phase == Phase::Serving)
    {
        setBallOnPaddle();
    }

    m_ball.update_ball_position(dt);
    handleWalls();
    launchBall();
    MovePaddle();
    if (m_phase == Phase::Playing){
    handleBrickHit();
    handlePaddleHit();
    removeDestroyedBricks();
    }
    if(m_bricks.empty()) m_phase = Phase::Cleared;
    startLevel();
    restart();
}
//used to capture current game state
GameState World::snapshot() const
{
    GameState state;
    state.capture(m_paddle, m_ball, m_bricks, m_player);
    return state;
}
//used to save current game state to a file
bool World::savetofile() const
{
    GameState state;
    state.capture(m_paddle, m_ball, m_bricks, m_player);
    
    return state.saveToFile("zapis.txt");
}
//used to load game state from a file
bool World::loadFromFile(const std::string& filename)
{
    GameState state;
    if (!state.loadFromFile(filename)) return false;

    state.apply(m_paddle, m_ball, m_bricks, brickSize(), m_player);

    const sf::Vector2f v = state.getBallVelocity();
    m_phase = (v.x == 0.f && v.y == 0.f) ? Phase::Serving : Phase::Playing;
    return true;
}