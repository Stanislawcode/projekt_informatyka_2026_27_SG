#include "game.h"


int main(){
    sf::Vector2f paddleposition(320.f, 500.f);
    sf::Vector2f paddledimentions(100.f, 20.f);
    sf::Vector2f ballspeed(100, 100);
    Paddle pad1(paddleposition, paddledimentions, 10.f);
    sf::Vector2f ballorigin(pad1.getX()+pad1.getWidth()/2,pad1.getY()-pad1.getHeight()/2 );
    Ball p1(ballorigin, ballspeed, 20);
    Game Game();
    Game.run();
    return 0;
}