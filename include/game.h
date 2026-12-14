#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include "world.h"
namespace{
    constexpr unsigned WINDOW_WIDTH = 800;
    constexpr unsigned WINDOW_HEIGHT = 600;

}

class Game{

    private:
    World m_world;

    public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target) const;
    GameState snapshot() const {return m_world.snapshot();}
    GameState savetofile() const {return m_world.savetofile();}


};


#endif