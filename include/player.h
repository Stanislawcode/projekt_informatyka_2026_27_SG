#include <string>
#include <SFML/Graphics.hpp>
#ifndef PLAYER_H
#define PLAYER_H

class Player
{
private:
    int m_lives;
    int m_score;
    int m_level;

public:
    Player(int lives = 3, int score = 0, int level = 0);

    void raiseScore(int Ds);
    void loseLife();
    bool GameOver() const;

    void setLifes(int hp);
    void setScore(int score);

    int getLives() const { return m_lives; }
    int getScore() const { return m_score; }
    int getLevel() const { return m_level; }

    void drawLives(sf::RenderTarget &target) const;
    void drawPoints(sf::RenderTarget &target, const sf::Font &font) const;
};

#endif