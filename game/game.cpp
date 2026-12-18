#include "game.h"
#include <algorithm>

//Thos namespace holds parameters used to set a new game world

namespace{
    World createNewWorld(){
        const sf::Vector2f WORLD_SIZE {WINDOW_WIDTH, WINDOW_HEIGHT};
        sf::Vector2f paddleposition(320.f, 500.f);
        sf::Vector2f paddledimentions(100.f, 20.f);
        sf::Vector2f ballspeed(100, 100);
        return World(
            Paddle(paddleposition, paddledimentions, 10.f),
            Ball({0.f,0.f},ballspeed,10.f),
            Player( 3, 0, 0),
            Window(WORLD_SIZE)
            
            );
    }
}
Game::Game():
m_world(createNewWorld()), m_font()
{
    if(!m_font.openFromFile("assets/arial.ttf"))
    throw std::runtime_error("Cannot load font\n");
}

void Game::update(sf::Time dt){
    m_world.tick(dt.asSeconds());
}

void Game::render(sf::RenderTarget& target) const{
    for (const auto& brick : m_world.bricks())
        brick.draw(target);
    m_world.ball().draw(target);
    m_world.paddle().draw(target);
    m_world.player().drawLives(target);
    m_world.player().drawPoints(target, m_font);

}