#include "gamestate.h"

void GameState::capture(const Paddle& paddle, const Ball& ball, const std::vector<Brick>& bricks)
{
    paddlePosition = {paddle.getX(), paddle.getY()};
    ballPosition   = {ball.getX(), ball.getY()};
    ballVelocity   = ball.getVelocity();
    //.clear() it to delete previous blocks data
    blocks.clear();                       
    for (const Brick& b : bricks)
        blocks.push_back({b.getPosition().x, b.getPosition().y, b.getHP()});
}