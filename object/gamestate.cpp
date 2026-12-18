#include "gamestate.h"
#include <iostream>
#include <fstream>

// GameStates purpose is to handle capturing current state of the game, saving it and loading

void GameState::capture(const Paddle &paddle, const Ball &ball, const std::vector<Brick> &bricks, const Player &player)
{
    paddlePosition = {paddle.getX(), paddle.getY()};
    ballPosition = {ball.getX(), ball.getY()};
    ballVelocity = ball.getVelocity();
    //.clear() to delete previous blocks data
    blocks.clear();
    for (const Brick &b : bricks)
        blocks.push_back({b.getPosition().x, b.getPosition().y, b.getHP(), b.getPoints()});
    playerLives = player.getLives();
    playerPoints = player.getScore();
}

// saves stored data to a file in a format:
//  PADDLE X Y
//  BALL X Y Vx Vy
//  PLAYERHP hit_points
//  SCORE player_score
//  BRICKCOUNT number_of_bricks_left
//  BRICK_DATA_FOR_EACH_BRICK_IN_FORMAT_IN_BlockData_STRUCT
bool GameState::saveToFile(const std::string &filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "PLAYERHP" << " " << playerLives << "\n";
    file << "SCORE" << " " << playerPoints << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto &block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << " " << block.points << "\n";
    }

    file.close();
    return file.good();
}
// loads data from save file, but before that checks it data is there, if it isn't doesn't load anything
bool GameState::loadFromFile(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false; // no save file

    std::string label;
    sf::Vector2f paddle, ballPos, ballVel;
    int HP, points;
    std::size_t count = 0;

    if (!(file >> label >> paddle.x >> paddle.y) || label != "PADDLE")
        return false;
    if (!(file >> label >> ballPos.x >> ballPos.y >> ballVel.x >> ballVel.y) || label != "BALL")
        return false;
    if (!(file >> label >> HP) || label != "PLAYERHP")
        return false;
    if (!(file >> label >> points) || label != "SCORE")
        return false;
    if (!(file >> label >> count) || label != "BLOCKS_COUNT")
        return false;

    std::vector<BlockData> loaded;
    for (std::size_t i = 0; i < count; ++i)
    {
        BlockData b;
        if (!(file >> b.x >> b.y >> b.hp >> b.points))
            return false;
        loaded.push_back(b);
    }

    // everything parsed correctly, so only now overwrite the fields
    paddlePosition = paddle;
    ballPosition = ballPos;
    ballVelocity = ballVel;
    playerLives = HP;
    playerPoints = points;
    blocks = loaded;

    file.close();
    return true;
}

// applies stored data to its corresponding components of the game
void GameState::apply(Paddle &paddle, Ball &ball, std::vector<Brick> &bricks, sf::Vector2f brickSize, Player &player) const
{
    paddle.setPosition(paddlePosition);
    ball.reset(ballPosition, ballVelocity);
    player.setLifes(playerLives);
    player.setScore(playerPoints);
    bricks.clear();
    for (const auto &b : blocks)
        bricks.emplace_back(sf::Vector2f(b.x, b.y), brickSize, b.hp, b.points);
}