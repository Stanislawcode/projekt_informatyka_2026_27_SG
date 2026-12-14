#include "gamestate.h"
#include <iostream>
#include <fstream>
void GameState::capture(const Paddle& paddle, const Ball& ball, const std::vector<Brick>& bricks)
{
    paddlePosition = {paddle.getX(), paddle.getY()};
    ballPosition   = {ball.getX(), ball.getY()};
    ballVelocity   = ball.getVelocity();
    //.clear() to delete previous blocks data
    blocks.clear();                       
    for (const Brick& b : bricks)
        blocks.push_back({b.getPosition().x, b.getPosition().y, b.getHP()});
}

bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);

    file<<paddlePosition.x<< " " << paddlePosition.y<<"\n";

    file<<ballPosition.x<<" "<<ballPosition.y<<" "<<ballVelocity.x<<" "<<ballVelocity.y<<"\n";

    file<<blocks.size()<<"\n";

    for(const auto& block : blocks){
        file<<block.x<<" "<<block.y<<" "<<block.hp<<"\n";
    }
    
    file.close();
    

}
