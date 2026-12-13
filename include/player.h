#include <string>
#ifndef PLAYER_H
#define PLAYER_H

class Player{
    private:
    std::string m_name;
    int m_lives;
    int m_score;
    int m_level;

    public:
    Player(std::string name= "No_name", int lives = 3, int score = 0, int level = 0);
    void raiseScore(int Ds);
    void loseLife();
    void setName();
    void riseLevel();

    bool GameOver() const;
    int getLives() const{return m_lives;}
    int getScore() const{return m_score;}
    int getLevel() const{return m_level;}
};


#endif