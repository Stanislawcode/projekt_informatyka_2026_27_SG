#include <iostream>
#include <SFML/Graphics.hpp>
#include "ball.h"
#include <algorithm>
#include <stdexcept>
Ball::Ball(sf::Vector2f position, sf::Vector2f velocity, float r_in) : 
m_position(position), m_v(velocity), r(r_in)
{

    if (r <= 0.f)
        throw std::invalid_argument("Radius must be positive");
    // makes ball into a ball graphiaclly
    ball.setRadius(r_in);
    ball.setOrigin(sf::Vector2f(r_in, r_in));
    ball.setFillColor(sf::Color(150, 50, 250));
    ball.setOutlineThickness(2.f);
    ball.setOutlineColor(sf::Color(250, 150, 100));
    ball.setPosition(m_position);
}
// moves ball with the passing of time
void Ball::update_ball_position(float dt)
{
    m_position.x = m_position.x + m_v.x * dt;
    m_position.y = m_position.y + m_v.y * dt;
    ball.move(m_v * dt);
}
// sets X posioton of the ball
void Ball::setX(float x)
{
    ball.setPosition({x, ball.getPosition().y});
}
// sets Y position of the ball
void Ball::setY(float y)
{
    ball.setPosition({ball.getPosition().x, y});
}
// block of functions used to change directions of the ball
void Ball::goLeft() { m_v.x = -std::abs(m_v.x); }
void Ball::goRight() { m_v.x = std::abs(m_v.x); }
void Ball::goUp() { m_v.y = -std::abs(m_v.y); }
void Ball::goDown() { m_v.y = std::abs(m_v.y); }

// checks if ball edges are right on / outside of sreen edges, if true changes the direction that ball is moving in
void Ball::WallCollision(sf::Vector2f window)
{
    sf::Vector2f p = ball.getPosition();
    if (p.x + r >= window.x || p.x - r <= 0)
        m_v.x *= -1;
    if (p.y + r >= window.y || p.y - r <= 0)
        m_v.y *= -1;
}
// allows to set speed of the ball
void Ball::setVelocity(sf::Vector2f veloctiy)
{
    m_v = veloctiy;
}
// allows to set position and velocity of the ball,
// potition is set "twice" so that there wont be any possible desync between geometry and graphics,
// call it paranoia after it happened in the past
void Ball::reset(sf::Vector2f position, sf::Vector2f velocity)
{
    m_position = position;
    m_v = velocity;
    ball.setPosition(position);
}
