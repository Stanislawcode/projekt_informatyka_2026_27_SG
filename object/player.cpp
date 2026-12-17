#include "player.h"
#include <stdexcept>
#include <SFML/Graphics.hpp>
Player::Player( int lives, int score, int level):

m_lives(lives),
m_score(score),
m_level(level)
{
if (m_lives <= 0) throw std::invalid_argument("Cannot create player with <=0 lives");
if (m_score < 0) throw std::invalid_argument("Cannot create player with negative score");
if (m_level < 0) throw std::invalid_argument("Cannot create player on negative level");
}

bool Player::GameOver() const {return m_lives <= 0;}

void Player::raiseScore(int Ds){m_score += Ds;}

void Player::resetLifes(){
    m_lives = 3;
}
void Player::loseLife()
{
    if (m_lives > 0)
    m_lives -= 1;
}
void Player::drawLives(sf::RenderTarget &target)const{
    float rad = 6.0f;
    float spacing = 18.0f;

    sf::CircleShape life;
    life.setRadius(rad);
    life.setFillColor(sf::Color::Red);
    for (int i = 0; i < m_lives; i++){
        life.setPosition({10.0f + i * spacing, 10.0f});
        target.draw(life);
    }
}
//void Player::drawPoints(sf::RenderTarget &target, sf::Vector2u window)const{
//    const float rightedge = window.x - 10.f;
    //sf::Text text();
//}