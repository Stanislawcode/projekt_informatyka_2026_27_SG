#include "window.h"
#include <stdexcept>

Window::Window(sf::Vector2f size) : m_size(size)
{
    if (size.x <= 0.f || size.y <= 0.f)
        throw std::invalid_argument("Dimentions must be positive");
}

sf::Vector2f Window::getSize() const { return m_size; }