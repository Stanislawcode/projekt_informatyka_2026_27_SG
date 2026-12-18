#include "paddle.h"
#include "ball.h"
#include <stdexcept>

Paddle::Paddle(sf::Vector2f position, sf::Vector2f size, float vx) : 
m_position(position), m_size(size), vx(vx)
{
    if (size.x <= 0 || size.y <= 0)
        throw std::invalid_argument("Dimentions must be positive");
    shape.setSize(m_size);
    shape.setOrigin({0, 0});
    shape.setPosition(m_position);
    shape.setFillColor(sf::Color::Blue);
}
// moves paddle right
void Paddle::moveRight()
{
    m_position.x = m_position.x + vx;
    shape.setPosition(m_position);
}
// moves paddle left
void Paddle::moveLeft()
{
    m_position.x = m_position.x - vx;
    shape.setPosition(m_position);
}
// "traps" the paddle in window dimentions
void Paddle::clampToBounds(sf::Vector2f window)
{
    if (m_position.x <= 0)
        m_position.x = 0;
    if (m_position.x + m_size.x >= window.x)
        m_position.x = window.x - m_size.x;
    shape.setPosition(m_position);
};
// allows to set position (used to load from save file)
void Paddle::setPosition(sf::Vector2f position)
{
    m_position = position;
    shape.setPosition(m_position);
}