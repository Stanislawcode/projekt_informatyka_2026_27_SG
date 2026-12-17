#include <string>
#include <SFML/Graphics.hpp>
#ifndef PLAYER_H
#define PLAYER_H

class Player{
    private:
    int m_lives;
    int m_score;
    int m_level;

    public:
    Player(int lives = 3, int score = 0, int level = 0);
    void raiseScore(int Ds);
    void loseLife();
    bool GameOver() const;
    void resetLifes();
    
    int getLives() const{return m_lives;}
    int getScore() const{return m_score;}
    int getLevel() const{return m_level;}

    void drawLives(sf::RenderTarget &target)const;
   // void drawPoints(sf::RenderTarget &target, sf::Vector2u window)const;
};


#endif