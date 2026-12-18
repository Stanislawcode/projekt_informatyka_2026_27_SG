#include "player.h"
#include <stdexcept>
#include <SFML/Graphics.hpp>
Player::Player(int lives, int score, int level) :

                                                  m_lives(lives),
                                                  m_score(score),
                                                  m_level(level)
{
    if (m_lives <= 0)
        throw std::invalid_argument("Cannot create player with <=0 lives");
    if (m_score < 0)
        throw std::invalid_argument("Cannot create player with negative score");
    if (m_level < 0)
        throw std::invalid_argument("Cannot create player on negative level");
}

bool Player::GameOver() const
{ 
    return m_lives <= 0; 
}

void Player::raiseScore(int Ds) 
{ 
    m_score += Ds; 
}

void Player::setLifes(int hp)
{
    m_lives = hp;
}
void Player::setScore(int score)
{
    m_score = score;
}
void Player::loseLife()
{
    if (m_lives > 0)
        m_lives -= 1;
}
void Player::drawLives(sf::RenderTarget &target) const
{
    float rad = 6.0f;
    float spacing = 18.0f;

    sf::CircleShape life;
    life.setRadius(rad);
    life.setFillColor(sf::Color::Red);
    for (int i = 0; i < m_lives; i++)
    {
        life.setPosition({10.0f + i * spacing, 10.0f});
        target.draw(life);
    }
}
void Player::drawPoints(sf::RenderTarget &target, const sf::Font &font) const
{

    sf::Text text(font, "Score: " + std::to_string(m_score), 18);
    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x, 0.f});

    text.setPosition({static_cast<float>(target.getSize().x) - 10.f, 2.f});
    target.draw(text);
}