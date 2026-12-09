#include "game.h"
#include <algorithm>

namespace{
    World createNewWorld(){
        const sf::Vector2f WORLD_SIZE {WINDOW_WIDTH, WINDOW_HEIGHT};
        sf::Vector2f paddleposition(320.f, 500.f);
        sf::Vector2f paddledimentions(100.f, 20.f);
        sf::Vector2f ballspeed(100, 100);
        return World(
            Paddle(paddleposition, paddledimentions, 10.f),
            Ball({0.f,0.f},ballspeed,10.f),
            Window(WORLD_SIZE)
            );
    }
}
Game::Game():
m_WINDOW(sf::VideoMode({WINDOW_WIDTH,WINDOW_HEIGHT}), "Arkanoid_typesiii"), 
m_world(createNewWorld())
{m_WINDOW.setFramerateLimit(120);}

void Game::porocessEvent(){
    while (const auto event = m_WINDOW.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_WINDOW.close();
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) m_WINDOW.close();
        }
    }
}