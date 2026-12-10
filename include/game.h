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
    sf::RenderWindow m_WINDOW;
    World m_world;


    void porocessEvent();
    void update(float dt);
    void render(const World& world);

    public:
    Game();
    int run();



};


#endif