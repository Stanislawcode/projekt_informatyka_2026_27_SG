#ifndef GAMESTATE_H
#define GAMESTATE_H
#include "paddle.h"
#include "ball.h"
#include "brick.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paddle& paddle, const Ball& ball, const std::vector<Brick>& bricks);

    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paddle& paddle, Ball& ball, std::vector<Brick>& bricks, sf::Vector2f brickSize) const;
    
    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition()   const { return ballPosition; }
    sf::Vector2f getBallVelocity()   const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};
#endif