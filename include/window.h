#ifndef WINDOW_H
#define WINDOW_H
#include <SFML/Graphics.hpp>

// window class exists solely to set and get size of game window
class Window
{
private:
    sf::Vector2f m_size;

public:
    Window(sf::Vector2f size);

    sf::Vector2f getSize() const;
};

#endif