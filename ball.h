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
    void bounceX();
    void bounceY();
    void WallCollision(sf::Vector2u window);

    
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
       
       m_v.y *=-1;
        return b;
    }
    void setY(float y){ 
        ball.setPosition({ball.getPosition().x, y}); 
    }
    void draw(sf::RenderWindow& w)const{w.draw(ball);};
};
#endif