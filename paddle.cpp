#include "paddle.h"
#include "ball.h"
Paddle::Paddle(sf::Vector2f position, sf::Vector2f size, float vx):
    m_position(position), m_size(size) , vx(vx){
        shape.setSize(m_size);
        shape.setOrigin({0,0});
        shape.setPosition(m_position);
        shape.setFillColor(sf::Color::Blue);
    }
    void Paddle::moveRight(){
            m_position.x=m_position.x-vx;
            shape.setPosition(m_position);
    }
    void Paddle::moveLeft(){
            m_position.x=m_position.x+vx;
            shape.setPosition(m_position);
    }
    void Paddle::clampToBounds(sf::Vector2u window){
        if(m_position.x <=0)
        m_position.x = 0;
        if(m_position.x + m_size.x >= window.x)
        m_position.x = window.x - m_size.x;
        shape.setPosition(m_position);
    };