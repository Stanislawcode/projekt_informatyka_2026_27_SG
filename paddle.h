#ifndef PADDLE_H
#define PADDLE_H
#include <SFML/Graphics.hpp>

class Paddle{
    private:
    float x;
    float y;
    float width;
    float height;
    float vx;
    sf::RectangleShape shape;

    public:
    Paddle(float x, float y, float width, float height ,float vx);
    void draw(sf::RenderWindow& w) const {w.draw(shape);};

};
#endif