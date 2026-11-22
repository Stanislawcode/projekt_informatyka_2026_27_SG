#ifndef BALL_H
#define BALL_H
#include <SFML/Graphics.hpp>

class Ball{
    private:
    sf::CircleShape ball;
    sf::Vector2f v{200.f, 150.f};
    public:

    Ball(float x_in, float y_in);
    void move(float dx, float dy);
    

    void update(float dt,sf::Vector2u window){
        ball.move(v*dt);
        sf::Vector2f p=ball.getPosition();
        float d=2*ball.getRadius();
        if(p.x<0||p.x+d>window.x)v.x*=-1;
        if(p.y<0||p.y+d>window.y)v.y*=-1;
    }
    bool collidePaddle(sf){
        
    };
    void draw(sf::RenderWindow& w)const {w.draw(ball);};
};
#endif