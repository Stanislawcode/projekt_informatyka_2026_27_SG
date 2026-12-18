#include "brick.h"
#include <SFML/Graphics.hpp>
#include <stdexcept>

// colors of bricks according to their health points
const std::array<sf::Color, 4> Brick::m_colorLUT = {
    sf::Color::Transparent, // Hp = 0
    sf::Color::Red,         // Hp = 1
    sf::Color::Yellow,      // Hp = 2
    sf::Color::Blue         // Hp = 3
};

Brick::Brick(sf::Vector2f position, sf::Vector2f size, int hp, int points) : 
m_LifePoints(hp), m_isDestroyed(false), m_pionts(points)
{
    if (size.x <= 0 || size.y <= 0)
        throw std::invalid_argument("Dimentions must be positive");
    if (hp < 0)
        throw std::invalid_argument("Hp must not be negative");
    if (points < 0)
        throw std::invalid_argument("Points must not be negative");

    setPosition(position);
    setSize(size);
    setOutlineThickness(1.f);
    updateColor();
}
// updates color of a brick according to its hp
void Brick::updateColor()
{
    if (m_LifePoints >= 0 && m_LifePoints < (int)m_colorLUT.size())
        setFillColor(m_colorLUT[m_LifePoints]);
}
// lowers hp when hit if the brick isn't already destroyed
//  changes brick status to destroyed then hp is lower or equal to 0
void Brick::BallHitBrick()
{
    if (isDestroyed() == true)
        return;
    else
    {
        m_LifePoints = m_LifePoints - 1;
        updateColor();
        if (m_LifePoints <= 0)
            m_isDestroyed = true;
    }
}

bool Brick::isDestroyed() const
{
    if (m_LifePoints <= 0)
    {
        return true;
    }
    else
        return false;
}
