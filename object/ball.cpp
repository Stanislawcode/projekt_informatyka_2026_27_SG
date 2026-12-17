#include <iostream>
#include <SFML/Graphics.hpp>
#include "ball.h"
#include <algorithm>
#include <stdexcept>
Ball::Ball(sf::Vector2f position,sf::Vector2f velocity, float r_in):
m_position(position), m_v(velocity), r(r_in)
{
    if(r <= 0.f) throw std::invalid_argument("Radius must be positive");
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
void Ball::goLeft()  { m_v.x = -std::abs(m_v.x); }
void Ball::goRight() { m_v.x =  std::abs(m_v.x); }
void Ball::goUp()    { m_v.y = -std::abs(m_v.y); }
void Ball::goDown()  { m_v.y =  std::abs(m_v.y); }
void Ball::WallCollision(sf::Vector2f window){
    sf::Vector2f p = ball.getPosition();
    if (p.x + r >= window.x || p.x - r <= 0) m_v.x *= -1;
    if (p.y + r >= window.y || p.y - r <= 0) m_v.y *= -1;
}
void Ball::setVelocity(sf::Vector2f veloctiy){
    m_v = veloctiy;
}
void Ball::reset(sf::Vector2f position, sf::Vector2f velocity){
    m_position = position;
    m_v = velocity;                 
    ball.setPosition(position);
}

