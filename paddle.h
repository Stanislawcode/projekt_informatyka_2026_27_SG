#ifndef PADDLE_H
#define PADDLE_H
#include <SFML/Graphics.hpp>

class Paddle{
    private:
    float x;
    float y;
    float width;
    float height;
    float vx;
    sf::RectangleShape shape;

    public:
    Paddle(float x, float y, float width, float height ,float vx);
    
    void moveLeft(){
            x=x-vx;
            shape.setPosition({x,y});
    };
    void moveRight(){
            x=x+vx;
            shape.setPosition({x,y});
    };
    void clampToBounds(sf::Vector2u window){
        if(x - width/2 <=0)
        x = width / 2;
        if(x+width/2 >= window.x)
        x = window.x - width / 2;
        shape.setPosition({x,y});
    };

    void draw(sf::RenderWindow& w) const {w.draw(shape);};
    
    
    float getX() const { return x; }
    float getY() const { return y; }
    float getWidth() const { return width; }
    float getHeight() const { return height; }


};
#endif