#include <iostream>
#include <SFML/Graphics.hpp>
#include "ball.h"

Ball::Ball(float x_in, float y_in)
{
    ball.setRadius(20.f);
    ball.setFillColor(sf::Color(150,50,250));
    ball.setOutlineThickness(2.f);
    ball.setOutlineColor(sf::Color(250,150,100));
    ball.setPosition(sf::Vector2f(x_in,y_in));
}
void Ball::move(float dx, float dy)
{
    ball.move(sf::Vector2f(dx,dy));
}