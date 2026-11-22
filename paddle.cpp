#include "paddle.h"

Paddle::Paddle(float x, float y, float width, float height, float vx):
    x(x),y(y),width(width),height(height),vx(vx){
        shape.setSize({width,height});
        shape.setOrigin({width/2.f,height/2.f});
        shape.setPosition({x,y});
        shape.setFillColor(sf::Color::Blue);
    }
    //void Paddle::moveLeft(){
   
    //};