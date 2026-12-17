#ifndef BALL_H
#define BALL_H
#include <SFML/Graphics.hpp>

class Ball{
    private:
    sf::Vector2f m_position;
    sf::CircleShape ball;
    sf::Vector2f m_v{200.f, 150.f};
    float r = 20.f;
    public:

    Ball(sf::Vector2f position, sf::Vector2f velocity, float r_in);
    void move(float dx, float dy);
    void update_ball_position(float dt);
    
    void WallCollision(sf::Vector2f window);
    void setVelocity(sf::Vector2f velocity); 
    void reset(sf::Vector2f position, sf::Vector2f velocity); 
    
    void bounceX();
    void bounceY();
    void goLeft();
    void goRight();
    void goUp();
    void goDown();

    float getX() const{ return ball.getPosition().x; } 
    float getY() const{ return ball.getPosition().y; }
    float getRadius() const{ return ball.getRadius(); }
    sf::Vector2f getVelocity() const{return m_v;}

    void setX(float x){ 
        ball.setPosition({x,ball.getPosition().y }); 
    }
    void setY(float y){ 
        ball.setPosition({ball.getPosition().x, y }); 
    }
    void draw(sf::RenderTarget &target)const{target.draw(ball);};
};
#endif