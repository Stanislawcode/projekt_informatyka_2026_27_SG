#include "player.h"
#include <stdexcept>
Player::Player(std::string name, int lives, int score, int level):
m_name(name),
m_lives(lives),
m_score(score),
m_level(level)
{
if (name.length()<=0)throw std::invalid_argument("Name characters cannot be negative");
if (lives <= 0) throw std::invalid_argument("Cannot create player with <=0 lives");
if (m_score < 0) throw std::invalid_argument("Cannot create player with negative score");
if (m_level < 0) throw std::invalid_argument("Cannot create player on negative level");
}

bool Player::GameOver() const {return m_lives <= 0;}

void Player::raiseScore(int Ds){m_score += Ds;}

void Player::loseLife()
{
    if (m_lives > 0)
    m_lives -= 1;
}