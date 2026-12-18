#ifndef GAMESTATE_H
#define GAMESTATE_H
#include "paddle.h"
#include "ball.h"
#include "brick.h"
#include "player.h"

// structre of how brick data will be stored
struct BlockData
{
    float x, y;
    int hp;
    int points;
};

class GameState
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int playerLives;
    int playerPoints;

public:
    // main fiunctionality of this class
    void capture(const Paddle &paddle, const Ball &ball, const std::vector<Brick> &bricks, const Player &player);
    bool saveToFile(const std::string &filename);
    bool loadFromFile(const std::string &filename);
    void apply(Paddle &paddle, Ball &ball, std::vector<Brick> &bricks, sf::Vector2f brickSize, Player &player) const;

    // getters used to restore game satate after loading from file
    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    int getPlyerLives() const { return playerLives; }
    int getPlayerPoints() const { return playerPoints; }
    const std::vector<BlockData> &getBlocks() const { return blocks; }
};
#endif