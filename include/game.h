#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include "world.h"
#include <stdexcept>
namespace
{
    constexpr unsigned WINDOW_WIDTH = 800;
    constexpr unsigned WINDOW_HEIGHT = 600;
}

class Game
{

private:
    World m_world;
    sf::Font m_font;

public:
    //__brings game into existance__
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget &target) const;

    //__save management__
    GameState snapshot() const { return m_world.snapshot(); }
    bool savetofile() const { return m_world.savetofile(); }
    bool loadFromFile(const std::string &filename) { return m_world.loadFromFile(filename); }
};

#endif