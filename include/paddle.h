#ifndef PADDLE_H
#define PADDLE_H
#include <SFML/Graphics.hpp>

class Paddle{
    private:
    sf::Vector2f m_position;
    sf::Vector2f m_size;
    float vx;
    sf::RectangleShape shape;

    public:
    Paddle(sf::Vector2f position, sf::Vector2f size ,float vx);
    
    void moveLeft();
    void moveRight();
    void clampToBounds(sf::Vector2f window);
    void setPosition(sf::Vector2f position);
    
    float getX() const { return shape.getPosition().x; }
    float getY() const { return shape.getPosition().y; }
    float getWidth() const { return shape.getSize().x; }
    float getHeight() const { return shape.getSize().y; }

    void draw(sf::RenderTarget &target)const{target.draw(shape);};

};
#endif