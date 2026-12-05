#include <iostream>
#include <SFML/Graphics.hpp>
#include "ball.h"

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
//void Ball::move(float dx, float dy)
//{
//    ball.move(sf::Vector2f(dx,dy));
//}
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
    if (m_position.x + r >= window.x || m_position.x - r <= 0) m_v.x *= -1;
    if (m_position.y + r >= window.y || m_position.y - r <= 0) m_v.y *= -1;
}