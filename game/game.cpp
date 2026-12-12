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
void Game::update(float dt){
    if (m_WINDOW.hasFocus())
    {
    m_world.tick(dt);    
    }
}
void Game::render(const World& world){
    m_WINDOW.clear(sf::Color::Black);
    const Ball &Ball = world.ball();
    const Paddle &Paddle = world.paddle();
     for (const auto &block : world.bricks())
        {
            block.draw(m_WINDOW);
        }

        // baal.exe draw
        Ball.draw(m_WINDOW);
        // paddle draw
        Paddle.draw(m_WINDOW);
        m_WINDOW.display();
}
int Game::run(){
    sf::Clock clock;

    while (m_WINDOW.isOpen())
    {
        const float dt = clock.restart().asSeconds();
        porocessEvent();
        update(dt);
        render(m_world);
    }
    return 0;
}