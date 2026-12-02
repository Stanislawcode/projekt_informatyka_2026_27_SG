#include "brick.h"
#include <SFML/Graphics.hpp>

const std::array<sf::Color, 4> Brick::m_clorLUT={
    sf::Color::Transparent, // Hp = 0
    sf::Color::Red,         // Hp = 1
    sf::Color::Yellow,      // Hp = 2
    sf::Color::Blue         // Hp = 3
};

Brick::Brick(sf::Vector2f position, sf::Vector2f size, int hp):
m_LifePoints(hp), m_isDestroyed(false){
    setFillColor(sf::Color::Blue);
    setPosition(position);
    setSize(size);
    setOutlineThickness(2.f);
    //updateColor();
}



