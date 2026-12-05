#include <iostream>
#include <SFML/Graphics.hpp>
#include "ball.h"
#include <algorithm>

Ball::Ball(sf::Vector2f position,sf::Vector2f velocity, float r_in):
m_position(position), m_v(velocity), r(r_in)
{
    ball.setRadius(r_in);
    ball.setOrigin(sf::Vector2f(r_in,r_in));
    ball.setFillColor(sf::Color(150,50,250));
    ball.setOutlineThickness(2.f);
    ball.setOutlineColor(sf::Color(250,150,100));
    ball.setPosition(m_position);

}
void Ball::update_ball_position(float dt){
    m_position.x = m_position.x + m_v.x*dt;
    m_position.y = m_position.y + m_v.y*dt;
    ball.move(m_v*dt);

}
void Ball::bounceX(){
    m_v.x *= -1;
}
void Ball::bounceY(){
    m_v.y *= -1;
}
void Ball::WallCollision(sf::Vector2u window){
    sf::Vector2f p = ball.getPosition();
    if (p.x + r >= window.x || p.x - r <= 0) m_v.x *= -1;
    if (p.y + r >= window.y || p.y - r <= 0) m_v.y *= -1;
}
void Ball::collision(sf::Vector2f object_pos, sf::Vector2f object_size){
    sf::Vector2f p = ball.getPosition();
    if(p.x + r > object_pos.x &&
    p.x - r < object_pos.x + object_size.x &&
    p.y + r > object_pos.y &&
    p.y - r < object_pos.y + object_size.y){
        float overlapX = std::min(( p.x + r ) - ( object_pos.x ) , ( object_pos.x - object_size.x ) - ( p.x - r ));
        float overlapY = std::min(( p.y + r ) - ( object_pos.y ) , ( object_pos.y + object_size.y ) - ( p.y - r ));
        
        if(overlapX < overlapY) bounceX();
        else bounceY();
    }


}