#ifndef BALL_H
#define BALL_H
#include <SFML/Graphics.hpp>
#include "paddle.h"
class Ball{
    private:
    sf::CircleShape ball;
    sf::Vector2f v{200.f, 150.f};
    float r = 20.f;
    public:

    Ball(float x_in, float y_in, float r_in);
    void move(float dx, float dy);
    

    void update(float dt,sf::Vector2u window){
        ball.move(v*dt);
        sf::Vector2f p=ball.getPosition();
        float r=ball.getRadius();
        if(p.x-r<0||p.x+r>window.x)v.x*=-1;
        if(p.y-r<0)v.y*=-1;
    }
    float getX() const{
         return ball.getPosition().x; 
    } 
    float getY() const{
         return ball.getPosition().y; 
    }
    float getRadius() const{
        return ball.getRadius(); 
    }
    bool collidePaddle(bool b){  
        b = true;
       
       v.y *=-1;
        return b;
    }
    void setY(float y){ 
        ball.setPosition({ball.getPosition().x, y}); 
    }
    void draw(sf::RenderWindow& w)const{w.draw(ball);};
};
#endif